"""Compile translations against the actual native symbols and Latin fonts.

The English text remains in the original source files. Translate by the
address of the original, never by searching the displayed bytes in RAM.
"""
from collections import Counter
from functools import lru_cache
import re

if __package__:
    from . import gen3 as g
else:
    import gen3 as g


@lru_cache(None)
def codes():
    return {k:int(v,16) for k,v in re.findall(r"^'(.)'\s*=\s*([A-F0-9]{2})",g.read('charmap.txt'),re.M)}


@lru_cache(None)
def widths(font):
    body=g.read('src/fonts.c').split('gFont'+font+'LatinGlyphWidths[] = {')[1].split('};')[0]
    return [int(v) for v in re.findall(r'\d+',body)]


def width(text,font='Normal'):
    text=text.replace("'",'’')
    raw=widths(font)
    glyph=codes()
    assert all(k in glyph for k in text),('unknown glyph',text,set(text)-glyph.keys())
    return sum(raw[glyph[k]] for k in text)


def rows(filename):
    data={}
    for row in g.rows(filename):
        name,s=row.split('|')
        assert name not in data and s and s==s.strip(),row
        data[name]=s.replace('~',' ')
    return data


def literals(filename):
    return dict(re.findall(r'\bu8 ([gs]Text_\w+)\[\]\s*=\s*_\(\s*"(.*?)"\);',g.read(filename)))


def variables(phrase):
    return Counter(t for t in re.findall(r'\{([A-Z0-9_ ]+)\}',phrase)
                   if t not in ('B_TRAINER1_CLASS','B_TRAINER2_CLASS','B_PARTNER_CLASS','PKMN','LV'))


def table(name,fr):
    out=[]
    entries=[]
    for i,(symbol,phrase) in enumerate(fr.items()):
        phrase=phrase.replace("'",'’')
        assert '"' not in phrase and '$' not in phrase and len(phrase)<256,symbol
        width(re.sub(r'\{[^}]*\}|\\[lnp]','',phrase))
        out.append(f'static const u8 sEbt{name}Fr{i}[] = _("{phrase}");')
        entries.append(f'    {{{symbol}, sEbt{name}Fr{i}}},')
    return '\n'.join(out+['static const struct EbtTranslation sEbt'+name+'Pairs[] = {']+entries+['};'])


def messages():
    fr=rows('battle-fr.txt')
    native='src/battle_message.c'
    source=g.read(native)
    dictionary=literals(native)
    for key,body in re.findall(r'(gText_\w+)::\n((?:\s*\.string .*?\n)+)',g.read('data/text/pc_transfer.inc')):
        dictionary[key]=''.join(re.findall(r'"(.*)"',body))
    all_ids=set(re.findall(r'\[STRINGID_\w+ - BATTLESTRINGS_TABLE_START\] = (\w+),',source))
    assert not all_ids-fr.keys()-{'sText_EmptyString4','gText_EmptyString3'},all_ids-fr.keys()
    for symbol,s in fr.items():
        key=dictionary[symbol]
        assert variables(s)==variables(key),(symbol,variables(s),variables(key))
        assert s.count(r'\p')==key.count(r'\p'),('pages',symbol)
    g.write('battle_fr.h',table('Battle',fr))
    return len(all_ids),len(fr)


def lexicon():
    # Hardware window widths, measured with the original variable-width fonts.
    for row in g.rows('moves.txt'):
        k,fr,en,a,b=row.split('|')
        for text in [fr,en]:
            assert width(text,'Narrow')<=64,(k,text,width(text,'Narrow'))
        for text in [a,b]:
            assert width(text,'Small')<=230,(k,text,width(text,'Small'))
    for row in g.rows('abilities.txt'):
        k,fr,en,a,b=row.split('|')
        for text in [a,b]:
            assert width(text,'Small')<=230,(k,text)
    for row in g.rows('equipment.txt'):
        k,cat,allowed,fr,en,a,b=row.split('|')
        for text in [a,b]:
            assert width(text,'Small')<=230,(k,text)


def party():
    fr=rows('party-fr.txt')
    original=literals('src/strings.c')
    for symbol,value in fr.items():
        assert variables(original[symbol])==variables(value),symbol
    out=[table('Party',fr),'static const u8 sBriefAbility[][2][36] = {']
    names=set()
    for line in g.rows('ability-short.txt'):
        key,a,b=line.split('|')
        assert key not in names and len(a)<36 and len(b)<36,(key,a,b)
        assert max(width(t,'Narrow') for t in (a,b))<=144,(key,a,b)
        names.add(key)
        out.append(('    [%s] = { _("%s"), _("%s") },'%(g.ability[key],a,b)).replace("'",'’'))
    assert names==g.ability.keys(),names^g.ability.keys()
    g.write('party_fr.h','\n'.join(out+['};']))
    for line in g.rows('moves.txt'):
        key,_,_,a,b=line.split('|')
        for text in (a,b):
            assert width(text)<=148 or any(max(width(text[:i]),width(text[i+1:]))<=148
                                           for i,t in enumerate(text) if t==' '),(key,text)


def build():
    count,phrases=messages()
    lexicon()
    party()
    print(f'EBT | {count} battle IDs | {phrases} French labels | Latin glyphs checked')


if __name__=='__main__':
    build()
