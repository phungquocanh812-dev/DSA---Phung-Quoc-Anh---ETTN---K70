# Đồ thị bản đồ giao thông và duyệt BFS

Chương trình C++ cài đặt đồ thị bản đồ giao thông theo hai cách lưu trữ (**ma trận kề** và **danh sách liên kết**), sau đó duyệt theo chiều rộng (BFS) bắt đầu từ **Hà Nội**.

## 1. Dữ liệu đồ thị

| Đỉnh | Địa danh | Đỉnh | Địa danh |
|---|---|---|---|
| 1 | Hà Nội | 7 | Hưng Yên |
| 2 | Bắc Ninh | 8 | Phủ Lý |
| 3 | Bắc Giang | 9 | Hòa Bình |
| 4 | Uông Bí | 10 | Sơn Tây |
| 5 | Hải Phòng | 11 | Thái Nguyên |
| 6 | Hải Dương | | |

| Cạnh | Nối | Cạnh | Nối |
|---|---|---|---|
| D1 | 1 – 6 | D8 | 1 – 2 |
| D2 | 6 – 7 | D9 | 2 – 3 |
| D3 | 7 – 8 | D10 | 3 – 4 |
| D4 | 8 – 1 | D11 | 2 – 4 |
| D5 | 1 – 9 | D12 | 4 – 5 |
| D6 | 1 – 10 | D13 | 6 – 5 |
| D7 | 1 – 11 | | |

## 2. Hai cách lưu trữ

### Cách 1: Ma trận kề

Dùng mảng hai chiều `a[N+1][N+1]`. `a[u][v] = 1` nếu có đường nối u và v, ngược lại bằng 0. Đồ thị vô hướng nên ma trận đối xứng.

### Cách 2: Danh sách liên kết (danh sách kề)

Dùng mảng con trỏ `ds[N+1]`. `ds[u]` trỏ tới danh sách liên kết chứa các đỉnh kề với u, được sắp theo thứ tự tăng dần. Mỗi cạnh tạo ra 2 nút.

## 3. Thuật toán BFS

1. Đưa đỉnh xuất phát vào hàng đợi và đánh dấu đã thăm.
2. Lấy đỉnh u ở đầu hàng đợi ra và in u.
3. Đưa mọi đỉnh kề với u **chưa thăm** vào cuối hàng đợi và đánh dấu đã thăm.
4. Lặp lại bước 2 và 3 đến khi hàng đợi rỗng.

Các đỉnh kề được xét theo số thứ tự tăng dần.

### Diễn biến hàng đợi

| Bước | Lấy ra | Thêm vào | Hàng đợi sau bước |
|---|---|---|---|
| 0 | | 1 | 1 |
| 1 | 1 | 2, 6, 8, 9, 10, 11 | 2, 6, 8, 9, 10, 11 |
| 2 | 2 | 3, 4 | 6, 8, 9, 10, 11, 3, 4 |
| 3 | 6 | 5, 7 | 8, 9, 10, 11, 3, 4, 5, 7 |
| 4 | 8 | | 9, 10, 11, 3, 4, 5, 7 |
| 5 | 9 | | 10, 11, 3, 4, 5, 7 |
| 6 | 10 | | 11, 3, 4, 5, 7 |
| 7 | 11 | | 3, 4, 5, 7 |
| 8 | 3 | | 4, 5, 7 |
| 9 | 4 | | 5, 7 |
| 10 | 5 | | 7 |
| 11 | 7 | | rỗng |

### Kết quả

Thứ tự duyệt: **1, 2, 6, 8, 9, 10, 11, 3, 4, 5, 7**

Hà Nội → Bắc Ninh → Hải Dương → Phủ Lý → Hòa Bình → Sơn Tây → Thái Nguyên → Bắc Giang → Uông Bí → Hải Phòng → Hưng Yên
