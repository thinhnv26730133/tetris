# Phân công commit: nhánh `feat/full-game`

Nhánh `feat/full-game` có 54 commit. Mỗi người phụ trách một nhóm commit theo đúng phần việc trong `PLAN.md`.

## Mỗi người cần làm gì (~1 giờ)
1. `git fetch && git switch feat/full-game`
2. Đọc từng commit của mình: `git show <mã commit>`
3. Chạy thử trạng thái game tại commit đó: `git switch --detach <mã commit>`, rồi `make && ./tetris`. Xong thì quay lại bằng `git switch feat/full-game`.
4. Viết 1–2 câu giải thích mỗi commit làm gì và tại sao, để dùng khi thuyết trình và vấn đáp.
5. Ghi lại lỗi tìm thấy hoặc câu hỏi vào nhóm chat

**Lưu ý:** các commit nối tiếp nhau thành một chuỗi, và commit của các người xen kẽ nhau. Vì vậy **không tách ra thành PR riêng cho từng người**: cả nhánh sẽ merge bằng 1 PR. Mỗi người chịu trách nhiệm hiểu, kiểm tra và trình bày phần của mình.

## Tổng quan

| Người | Phần việc | Số commit | Độ khó |
|---|---|---|---|
| Người 1 | Nền tảng, refactor, test, tài liệu | 13 | Khó |
| Người 2 | Xoay khối, hard drop, hold | 11 | Dễ |
| Người 3 | Vòng lặp game, điều khiển, pause, restart | 8 | Khó |
| Người 4 | Điểm số, level, 7-bag, điểm cao | 10 | Dễ – vừa |
| Người 5 | Giao diện | 12 | Vừa |

---

## Người 1: Nền tảng, refactor, test, tài liệu

| # | Commit | Nội dung |
|---|---|---|
| 7 | `d817794` | docs: Document rotate and hard drop keys |
| 17 | `7db05de` | refactor: Keep the falling piece out of board[] |
| 18 | `94de539` | refactor: Remove unused boardDelBlock() |
| 21 | `49db6b3` | refactor: Split the main loop into handleKey() and lockPiece() |
| 28 | `a3c382d` | windows: Enable ANSI escape codes in the Windows console |
| 29 | `2626aa6` | windows: Clear the Windows screen with ANSI codes instead of cls |
| 30 | `56c63aa` | terminal: Hide the cursor while the game runs |
| 31 | `b64c059` | terminal: Restore the terminal when the game is stopped with Ctrl+C |
| 47 | `edcb0f6` | refactor: Keep the controls line in one place |
| 49 | `37e14ff` | tests: Add unit tests for the board and a Makefile |
| 50 | `34890b3` | terminal: Stop the screen freezing in a real terminal |
| 53 | `d58ec54` | tests: Add a terminal test that plays a short game |
| 54 | `e2963c4` | docs: Rewrite the README for the finished game |

**Cần hiểu:** vì sao khối đang rơi không nằm trong `board[]`; vì sao `O_NONBLOCK` làm màn hình bị đứng (commit 50); `make test` và `make test-terminal` kiểm tra những gì.
**Cần kiểm tra:** build trên Windows (commit 28–29 chưa được test trên Windows).

## Người 2: Xoay khối, hard drop, hold

| # | Commit | Nội dung |
|---|---|---|
| 1 | `f4fdad0` | rotation: Add rotateBlock() to turn a piece 90 degrees |
| 2 | `6809fed` | rotation: Add tryRotate() that undoes a blocked rotation |
| 3 | `f9ba973` | rotation: Rotate the piece with the w key |
| 4 | `149bca5` | rotation: Add wall kicks to rotation |
| 5 | `b860fde` | hard-drop: Add hardDrop() that drops a piece until it lands |
| 6 | `d5ea7bb` | hard-drop: Hard drop with the space key |
| 8 | `eff0aab` | rotation: Reset piece rotation when it spawns |
| 23 | `04b911e` | hard-drop: Lock the piece right after a hard drop |
| 43 | `9f77d95` | hold: Add holdPiece() to put the current piece aside |
| 44 | `e093368` | hold: Hold the current piece with c |
| 51 | `f36bfe7` | tests: Test rotation, wall kicks, hard drop, 7-bag and hold |

**Cần hiểu:** công thức xoay `new[j][3-i] = old[i][j]`; vì sao wall kick cần thử ±2 cột (khối I); vì sao cần bảng `shapes[]` riêng.
**Cần kiểm tra:** xoay cả 7 khối khi sát tường trái và phải; hold 2 lần liên tiếp phải bị chặn.

## Người 3: Vòng lặp game, điều khiển, pause, restart

| # | Commit | Nội dung |
|---|---|---|
| 19 | `96ec389` | controls: Add readKey() that understands arrow keys |
| 20 | `fa59598` | controls: Control the game with arrow keys too |
| 22 | `685ad5f` | game-loop: Read keys every 20 ms, separately from gravity |
| 24 | `d5bfa8d` | levels: Speed up gravity as the level goes up |
| 25 | `6451cb4` | pause: Pause and resume with p |
| 26 | `b7df5e8` | restart: Add resetGame() to set up a fresh game |
| 27 | `d18b4ae` | restart: Stay on the game-over screen and restart with r |
| 46 | `6356988` | start-screen: Add a start screen that waits for a key |

**Cần hiểu:** phím mũi tên gửi mã gì trên Windows và trên Mac; vì sao tách việc đọc phím (20 ms) khỏi trọng lực; `fallTimer` hoạt động thế nào.
**Cần kiểm tra:** giữ phím mũi tên thì khối đi mượt; pause rồi resume; thua rồi bấm `r` chơi lại.

## Người 4: Điểm số, level, 7-bag, điểm cao

| # | Commit | Nội dung |
|---|---|---|
| 9 | `4bc4954` | scoring: Make removeLine() return the number of cleared lines |
| 10 | `a44e216` | scoring: Score cleared lines: 100/300/500/800 times level |
| 11 | `583e50a` | levels: Go up one level every 10 lines |
| 12 | `abb4299` | scoring: Give points for soft and hard drops |
| 13 | `23e8922` | 7-bag: Pick pieces with a 7-bag randomizer |
| 14 | `291fffd` | next-piece: Deal the next piece one turn early into nextB |
| 15 | `ab19745` | high-score: Load the high score from highscore.txt at start |
| 16 | `7143946` | high-score: Save a new high score when the game ends |
| 48 | `ad9ebbb` | high-score: Let tests choose where the high score is saved |
| 52 | `375470e` | tests: Test scoring, levels, speed and the high score file |

**Cần hiểu:** bảng điểm 100/300/500/800 × level; thuật toán xáo trộn Fisher-Yates trong 7-bag; vì sao test dùng file điểm cao riêng.
**Cần kiểm tra:** xóa 1 hàng ở level 1 được 100 điểm; đóng game rồi mở lại vẫn còn điểm cao.

## Người 5: Giao diện

| # | Commit | Nội dung |
|---|---|---|
| 32 | `1695577` | rendering: Draw each frame in one write without clearing the screen |
| 33 | `419d5ba` | board: Use a 10 x 20 playing field |
| 34 | `3459c86` | rendering: Draw cells two characters wide |
| 35 | `47ffa04` | colors: Give each piece its own color |
| 36 | `ccaf507` | side-panel: Show score, level, lines and best score next to the board |
| 37 | `de36fc0` | next-piece: Preview the next piece in the side panel |
| 38 | `c6a32a4` | side-panel: Show the controls under the board |
| 39 | `43f29f6` | ghost-piece: Show a ghost piece where the current piece will land |
| 40 | `ab2e604` | pause: Hide the board behind a PAUSED screen |
| 41 | `793aa2e` | game-over: Show a game-over box with the final score |
| 42 | `f61f973` | line-clear: Flash full rows white before clearing them |
| 45 | `ff197dd` | hold: Show the held piece in the side panel |

**Cần hiểu:** vì sao dùng `\033[H` thay cho xóa màn hình thì hết nhấp nháy; mã màu ANSI; cách tính vị trí ghost piece.
**Cần kiểm tra:** màu hiển thị đúng trên Mac và Windows; ghost piece đi theo khối đang rơi; màn hình pause che kín bảng.

---

## Kiểm tra chung trước khi merge
- [ ] `make test` đều `ok`
- [ ] `make test-terminal` là `terminal ok` (Mac / Linux)
- [ ] Build và chơi được trên Windows
- [ ] Mỗi người đã đọc và giải thích được commit của mình
