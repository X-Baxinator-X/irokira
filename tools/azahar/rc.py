"""Controls a running Azahar through its RPC server (Emulation -> Configure -> Debug -> Enable RPC server).
Steps as arguments, for example: python rc.py wait 2 key L+START shot panel
  wait S | key A+B [ms] | tap X,Y [ms] | circle X,Y [ms] | shot NAME | read ADDR N | write ADDR HEX
Key names: A B X Y L R START SELECT UP DOWN LEFT RIGHT. Circle Pad: -154..154, (0,154) is up.
Screenshots go to $SHOTS (default: shots/ next to this file)."""
import os, sys, time
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from AzaharRPC import AzaharRPC

GAMES = (0x00040000001B5000, 0x00040000001B5100)  # Ultra Sun, Ultra Moon
SHOTS = os.environ.get("SHOTS", os.path.join(HERE, "shots"))


def connect(timeout=40):
    end = time.time() + timeout
    while True:
        try:
            c = AzaharRPC(timeout=1.5)
            c.process_list()
            return c
        except (TimeoutError, OSError):
            if time.time() > end:
                raise
            time.sleep(0.3)


def select_game(c):
    for pid, (title, _) in c.process_list().items():
        if title in GAMES:
            c.set_process(pid)
            return pid
    sys.exit("no Ultra Sun / Ultra Moon running")


def run(args):
    c = connect()
    ms = lambda d: int(args.pop(0)) if args and args[0].isdigit() else d
    while args:
        k = args.pop(0)
        if k == "wait":
            time.sleep(float(args.pop(0)))
        elif k == "key":
            keys = args.pop(0).split("+"); t = ms(120)
            for i in range(1, len(keys) + 1):  # press one after the other, like a person
                c.set_input(keys[:i]); time.sleep(0.05)
            time.sleep(t / 1000); c.set_input(); time.sleep(0.15)
        elif k == "tap":
            x, y = map(int, args.pop(0).split(",")); t = ms(120)
            c.set_input(touch=(x, y)); time.sleep(t / 1000); c.set_input(); time.sleep(0.15)
        elif k == "circle":
            x, y = map(int, args.pop(0).split(",")); t = ms(500)
            c.set_input(circle_pad=(x, y)); time.sleep(t / 1000); c.set_input(); time.sleep(0.1)
        elif k == "shot":
            os.makedirs(SHOTS, exist_ok=True)
            name = args.pop(0)
            open(os.path.join(SHOTS, name + ".png"), "wb").write(c.screenshot(1)); print("shot", name)
        elif k == "read":
            select_game(c); a = int(args.pop(0), 16)
            print(hex(a), c.read_memory(a, int(args.pop(0), 0)).hex())
        elif k == "write":
            select_game(c); a = int(args.pop(0), 16)
            print(c.write_memory(a, bytes.fromhex(args.pop(0))))
        else:
            sys.exit("unknown step " + k)


if __name__ == "__main__":
    run(sys.argv[1:])
