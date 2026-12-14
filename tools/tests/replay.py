"""Verify a private keypad witness on an unchanged ROM from an isolated cold start."""
from battle import *


def replay(report, output):
    check(report['rom']==sha256(ROM.read_bytes()).hexdigest(),'ROM revision differs')
    with tempfile.TemporaryDirectory(dir=output) as temp, closing(Game(Path(temp),output)) as game:
        game.inputs(report['commands'])
        current = session(game)
        last = report['matches'][-1]
        check(current['won'] == last['won'] and current['outcome'] == last['outcome'], current)
        check(current['locked'] == [tuple(pair) for pair in last['locked']], 'different roster')
        check(current['rival'] == last['rival'], current)
        if current['won'] == current['length']:
            check(desk(game)['scene']==17,'missing award')
        game.shot('replay')
        print('PASS: replay to',current['won'],'wins,',len(report['matches']),'battles')


if __name__ == '__main__':
    source = Path(sys.argv[1])
    replay(json.loads(source.read_text()), source.parent)
