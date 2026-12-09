"""Exercise both configurable controller shortcuts and analog riding with the released HGO ESP."""
from test_game import run_game, set_key


def check_horse_controller(stage, ini):
    ini = set_key(ini, "Controls", "sOBSEGamepadKeys", "LB+UP=35,LB+DOWN=29")
    setup = '''set horse to GetFormFromMod "Oblivion.esm" "02008C"
horse.Enable
horse.MoveTo Player 100 100 0
horse.SetOwnership
SetPlayersLastRiddenHorse horse
set value to GetModIndex "Horse Gameplay Overhaul.esp"
SetDebugMode 1 value'''
    (stage / "pad-mount.txt").write_text('''scn MountTestHorse
ref horse
begin gamemode
set horse to GetPCLastHorse
horse.Activate Player
end
''', encoding="ascii")
    (stage / "pad-gait.txt").write_text('''scn WatchController
short gait
short ctrl
short quickslot
short oldGait
short oldCtrl
short oldQuickslot
short started
begin gamemode
set gait to hgo.iHorseSpeed
set ctrl to IsKeyPressed3 29
set quickslot to IsControlPressed 22
if started == 0 || gait != oldGait || ctrl != oldCtrl || quickslot != oldQuickslot
    PrintToConsole "PAD-STATE %.0f %.0f %.0f" gait ctrl quickslot
    set oldGait to gait
    set oldCtrl to ctrl
    set oldQuickslot to quickslot
    set started to 1
endif
end
''', encoding="ascii")
    # The stick command returns to neutral before accepting the next chord.
    # Set up a trot to observe the original slow-key handler in isolation.
    steps = (
        "wait:4", "LB+UP", "wait:1", "LB+UP", "wait:7",
        "stick:L:0:0.7:3", "wait:1", "stick:L:0:1:7", "wait:1",
        "con:set hgo.iHorseSpeed to 2", "wait:2", "down:LB", "down:DOWN", "wait:2",
        "up:LB", "wait:2", "up:DOWN", "log",
    )
    (stage / "horse-pad.txt").write_text("\n".join(steps), encoding="ascii")
    trace = run_game(stage, ini, "horse-controller", None, "GuestInput", setup,
                     ["HGO Whistle: Added follow package to", "HGO Whistle: Removed follow package from",
                      "pad LB+UP: [pad hints]", "HGO: Player is mounting", "is now Walking",
                      "is now Trotting", "is now Galloping", "is stopping (with inertia)",
                      "pad log: [pad hints]", "pad script: done"], declarations="ref horse",
                     later_commands=[(2, "RunScriptLoop pad-gait.txt"), (9, "RunScriptFile pad-mount.txt")],
                     pad_script="@horse-pad.txt", quit_after=43)
    after_seed = trace.split("pad con: set hgo.iHorseSpeed to 2", 1)[1]
    for state in ("PAD-STATE 2 0 0", "PAD-STATE 1 1 0", "PAD-STATE 1 0 0"):
        if state not in after_seed:
            raise AssertionError(f"Missing {state!r} after setting up a trot")
        after_seed = after_seed.split(state, 1)[1]
    if any(line.endswith(" 1") for line in trace.splitlines() if "con: PAD-STATE " in line):
        raise AssertionError("D-pad Down also activated its original quickslot")
