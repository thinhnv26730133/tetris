"""End-to-end check in a real pseudo-terminal (macOS / Linux only).

Starts the game, stops reading output for 1 second like a busy terminal,
presses keys, and checks that the screen keeps updating, the score
changes and q quits. Catches bugs that piped input cannot, such as the
O_NONBLOCK screen freeze.

Run with: make test-terminal
"""
import os, pty, re, select, sys, time

binary = sys.argv[1] if len(sys.argv) > 1 else "./tetris"
pid, fd = pty.fork()
if pid == 0:
    os.execv(binary, [binary])

out = b""

def pump(secs, read=True):
    global out
    end = time.time() + secs
    while time.time() < end:
        ready, _, _ = select.select([fd], [], [], 0.02)
        if ready and read:
            try:
                out += os.read(fd, 65536)
            except OSError:
                return
        elif not read:
            time.sleep(0.02)

pump(0.5); os.write(fd, b"x")                # leave the start screen
pump(1.0, read=False)                        # busy terminal: nobody reads
for key in [b"a", b"\x1b[D", b"w", b"\x1b[A", b" ", b"d", b"\x1b[C", b" "]:
    os.write(fd, key); pump(0.3)
mark = len(out); pump(1.0)
os.write(fd, b"q"); pump(0.5)

wpid, _ = os.waitpid(pid, os.WNOHANG)
if wpid != pid:
    os.kill(pid, 9)

text = re.sub(rb"\x1b\[[0-9;?]*[A-Za-z]", b"", out).decode("utf-8", "replace")
scores = {int(s) for s in re.findall(r"SCORE\s*\n.*?(\d+)", text)}
checks = {
    "screen keeps updating": len(out) - mark > 10000,
    "score goes up":         max(scores, default=0) > 0,
    "q quits":               wpid == pid,
}
for name, ok in checks.items():
    print(f"  {'ok  ' if ok else 'FAIL'} {name}")
print("terminal", "ok" if all(checks.values()) else "FAILED")
sys.exit(0 if all(checks.values()) else 1)
