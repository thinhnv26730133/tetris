# Tetris

Trò chơi xếp khối chạy trên terminal, viết bằng C++17. Chạy được trên Windows, macOS và Linux.

## Build và chạy

| Hệ điều hành | Lệnh |
|---|---|
| macOS / Linux | `g++ -std=c++17 *.cpp -o tetris && ./tetris` |
| Windows (MinGW) | `g++ -std=c++17 *.cpp -o tetris.exe` rồi chạy `tetris.exe` |

Cửa sổ terminal cần tối thiểu 23 dòng × 72 cột. Trên Windows, cần Windows 10 trở lên để hiện màu.

## Phím điều khiển

| Phím | Tác dụng |
|---|---|
| `a` / `d` hoặc `←` / `→` | Sang trái / phải |
| `w` hoặc `↑` | Xoay 90° theo chiều kim đồng hồ |
| `s` / `x` hoặc `↓` | Xuống một dòng |
| `space` | Thả thẳng xuống đáy và khóa khối |
| `p` | Tạm dừng / tiếp tục |
| `r` | Chơi lại (sau khi thua) |
| `q` | Thoát |

## Tính năng

- 7 loại khối, mỗi loại một màu
- Xoay có wall kick: khối sát tường bị chặn sẽ tự dịch ngang để xoay được
- Bộ chọn 7-bag: cứ 7 khối liên tiếp thì mỗi loại xuất hiện đúng một lần
- Xem trước khối kế tiếp (NEXT)
- Hàng đầy nháy trắng trước khi bị xóa
- Màn hình bắt đầu, tạm dừng và kết thúc
- Điểm cao nhất lưu vào `highscore.txt` trong thư mục chạy game

## Điểm và tốc độ

| Hành động | Điểm |
|---|---|
| Xóa 1 / 2 / 3 / 4 hàng | 100 / 300 / 500 / 800 × level |
| Xuống một dòng | 1 |
| Thả thẳng xuống đáy | 2 mỗi dòng |

Cứ 10 hàng thì lên một level. Ở level 1 khối rơi mỗi 500 ms, mỗi level nhanh hơn 40 ms, nhanh nhất 100 ms.

## Kiểm thử

```sh
g++ -std=c++17 tests/test_rotation.cpp board.cpp piece.cpp -o build/test_rotation && ./build/test_rotation
g++ -std=c++17 tests/test_line_clear.cpp board.cpp piece.cpp score.cpp render.cpp platform.cpp -o build/test_line_clear && ./build/test_line_clear
```

Tạo thư mục `build/` trước nếu chưa có.

## Cấu trúc code

| File | Chức năng |
|---|---|
| `game.h` | Trạng thái và hàm dùng chung. Muốn đổi tên gì phải báo cả nhóm trước. |
| `platform.h/.cpp` | Bàn phím, con trỏ, màn hình và hàm chờ (Windows và POSIX) |
| `board.cpp` | Bàn chơi, kiểm tra va chạm, đánh dấu và xóa hàng đầy |
| `piece.cpp` | Hình dạng khối, 7-bag, sinh khối, xoay, thả nhanh |
| `score.cpp` | Điểm, level, tốc độ và điểm cao nhất |
| `render.cpp` | Vẽ bàn chơi, bảng thông tin và các màn hình |
| `main.cpp` | Vòng lặp game và xử lý phím |
