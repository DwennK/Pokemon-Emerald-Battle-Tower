"""Native 3 vs. 3 smoke tests covering all terminal conditions and privacy of preview."""
from battle import *

DOUBLE_KO = members("GEODUDE:CHOICE_BAND SHELLDER:SITRUS_BERRY PINECO:SILK_SCARF KOFFING WOOPER SPHEAL")
PASSIVE = members("RALTS RATTATA WOOPER GROWLITHE CHARMANDER PINECO")


def preview(game):
    # This monitor compares before and after the key sequence only. It never
    # supplies private choices to the player policy.
    address_cpu = address('gEbtSeries') + 44
    commitment = game.block(address_cpu, 3)
    game.capture('preview', 'a')
    game.capture('public', 'r d a')
    check(not session(game)['count'], 'opponent is read only')
    game.inputs('l u a d a')  # two expensive choices can never be finished
    check(desk(game)['scene']==10 and session(game)['count']==1, 'impossible second pick')
    game.inputs('a d d a d a')
    game.capture('order')
    check(session(game)['count']==3, session(game))
    game.inputs('u a')
    check(session(game)['order'][:2]==[0,4], 'renumber')
    game.inputs('b b b')
    check(desk(game)['scene']==12 and game.block(address_cpu,3)==commitment, 'changed opponent commitment')
    game.order([0,3,4])
    game.capture('vs')
    game.inputs('b s')
    check(game.block(address_cpu,3)==commitment, 'changed at VS')


def forfeit(game, test_bag=False):
    game.wait()
    if test_bag:
        game.cursor("gActionSelectionCursor",1)
        game.capture("bag-blocked","95")
        game.wait()
        check(not game.read('gBattleOutcome',True), 'bag')
    game.cursor("gActionSelectionCursor",3)
    game.wait("yesNo")
    game.capture("forfeit","8")
    game.inputs('u a')
    return game.play(captures=True)


def check_run():
    output = Path(tempfile.mkdtemp(prefix='outcomes-',dir=ROOT/'.local'))
    print(output,flush=True)
    for result, team, order in [(1,PILOT,[0,3,4]),(2,PASSIVE,[0,2,4]),(3,DOUBLE_KO,[1,2,0]),(4,PILOT,[0,3,4])]:
        path = output / str(result)
        path.mkdir()
        with tempfile.TemporaryDirectory(dir=path) as temp, closing(Journey(Path(temp),path)) as game:
            game.inputs(BOOT + (' s 24 a 64 y d d a b 190 ' if result!=4 else ' ') + STADIUM)
            game.capture('registration')
            game.enter(team)
            game.capture('brief')
            if result==1:
                preview(game)
            else:
                game.order(order)
            if result == 3:
                # The settings detour changes the timer. Start the double KO on a fixed frame.
                game.inputs('1')
            game.begin()
            if result==4:
                actual = forfeit(game,True)
            else:
                policy = {1:basic, 2:lambda v,h:3 if v['own']==194 else 2,
                          3:lambda v,h:v['moves'].index(g.moves['EXPLOSION'])}[result]
                actual = game.play(policy,captures=True)
            after = session(game)
            game.flush()
            check(actual==result and after['won']==int(result==1) and after['credits']==int(result==1),after)
            check(after['faints']==(3 if result in (2,3) else 0),after)
            check(not game.read('gPlayerPartyCount',True) and not game.read('gEnemyPartyCount',True),'party leak')
    print("PASS: preview, commitment, three battlers, bag, win, loss, draw, forfeit, KO and credit counters")


if __name__ == "__main__":
    check_run()
