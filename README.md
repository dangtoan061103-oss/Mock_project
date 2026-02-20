# 🚗 Automotive Infotainment System - Music Player Module

![C++](https://img.shields.io/badge/Language-C%2B%2B17-blue.svg)
![Build](https://img.shields.io/badge/Build-CMake-green.svg)
![Platform](https://img.shields.io/badge/Platform-Windows%20%7C%20Linux-lightgrey.svg)
![Architecture](https://img.shields.io/badge/Architecture-MVC-orange.svg)

> **"High-performance, embedded-style music player simulation designed for automotive environments."**

Dự án này là một mô phỏng phần mềm hệ thống giải trí trên ô tô (Infotainment), được xây dựng bằng **Modern C++ (C++17)**. Hệ thống tập trung tối ưu hóa tài nguyên, tốc độ truy xuất dữ liệu cực nhanh ($O(1)$) và quản lý bộ nhớ an toàn, mô phỏng các yêu cầu khắt khe của lập trình nhúng.

---

## 📖 Table of Contents (Mục lục)

1. [Project Overview](#-project-overview)
2. [Key Features](#-key-features)
3. [System Architecture (MVC)](#-system-architecture-mvc)
4. [Data Structures & Complexity Analysis](#-data-structures--complexity-analysis)
5. [Algorithmic Logic Deep Dive](#-algorithmic-logic-deep-dive)
6. [Build & Installation](#-build--installation)
7. [User Manual](#-user-manual)
8. [Project Structure](#-project-structure)
9. [Future Roadmap](#-future-roadmap)

---

## 🌟 Project Overview

Trong môi trường ô tô, người lái xe cần tương tác nhanh chóng và hệ thống không được phép có độ trễ (Latency). Dự án này giải quyết các vấn đề cốt lõi:
- **Tốc độ:** Tìm kiếm bài hát tức thì trong hàng nghìn bài hát.
- **Trải nghiệm:** Các chế độ phát thông minh (Smart Shuffle, Auto Mix).
- **Ổn định:** Quản lý hàng đợi (Queue) và lịch sử (History) chặt chẽ không gây rò rỉ bộ nhớ.
- **Giao diện:** Console UI responsive, tự động co giãn theo kích thước màn hình (Auto-fit Terminal).

---

## 🚀 Key Features

### 1. Library Management & Indexing
- Tự động đánh chỉ mục (Indexing) toàn bộ bài hát khi khởi động.
- Hỗ trợ tìm kiếm theo **ID** (Unique) và **Title** (Gần đúng).

### 2. Multi-Tier Playback Queue (Hàng đợi đa tầng)
Hệ thống không chỉ dùng 1 danh sách, mà kết hợp 3 tầng dữ liệu:
- **Priority Queue (High Priority):** Các bài hát được chọn "Play Next" sẽ luôn được ưu tiên phát trước.
- **Main Queue (Normal Priority):** Danh sách phát thông thường (Album, Playlist).
- **History Stack:** Lưu vết các bài đã nghe, cho phép quay lại (Rewind) vô hạn.

### 3. Smart Shuffle (Non-Repetitive)
- Không dùng `rand()` ngẫu nhiên đơn thuần (dễ gây trùng bài).
- Sử dụng thuật toán **Cycle Detection**: Đảm bảo toàn bộ bài hát trong danh sách được phát hết 1 lượt trước khi có bất kỳ bài nào lặp lại.

### 4. Smart Mix (Recommendation Engine)
- Tính năng gợi ý nhạc tự động.
- Dựa trên 1 bài hát gốc (Seed Song), hệ thống tự động quét và thêm các bài hát "liên quan" (Cùng Ca sĩ, Cùng Album) vào danh sách phát.

### 5. Auto-Play Simulation
- Giả lập thời gian thực: `1 Real Second = 1 Minute Music Duration`.
- Sử dụng Multi-threading (`std::thread`) để đếm ngược thời gian mà không làm treo giao diện.

---

## 🏗 System Architecture (MVC)

Dự án tuân thủ nghiêm ngặt mô hình **Model-View-Controller** để tách biệt logic và giao diện.

### 1. Model (Logic Core)
Chịu trách nhiệm quản lý dữ liệu và trạng thái. Độc lập hoàn toàn với giao diện.
- `MusicLibrary`: Kho chứa dữ liệu gốc.
- `MusicPlayer`: Bộ điều khiển trạng thái (Playing, Paused, Next, Previous).
- `ShuffleManager`: Quản lý logic Random.

### 2. View (User Interface)
Chịu trách nhiệm hiển thị dữ liệu ra màn hình Console.
- Sử dụng **ANSI Escape Codes** để tạo màu sắc (Neon Style).
- Tính toán kích thước cửa sổ (`ioctl` trên Linux, `GetConsoleScreenBufferInfo` trên Windows) để vẽ bảng biểu tự động co giãn.

### 3. Controller (Bridge)
Cầu nối giữa User Input và System Logic.
- Nhận input từ bàn phím.
- Gọi Model để xử lý.
- Yêu cầu View cập nhật lại màn hình.

---

## 📊 Data Structures & Complexity Analysis

Dưới đây là bảng phân tích độ phức tạp thuật toán (Time Complexity) cho các thao tác chính:

| Feature | Cấu trúc dữ liệu (STL) | Thao tác | Time Complexity | Lý do lựa chọn |
| :--- | :--- | :--- | :---: | :--- |
| **Storage** | `std::vector<Song>` | Truy cập ngẫu nhiên | $O(1)$ | Cache locality tốt nhất cho CPU. |
| **Search ID** | `std::unordered_map` | Find by ID | $O(1)$ | Hash Table nhanh hơn Binary Search $O(\log N)$. |
| **Search Title** | `std::unordered_map` | Find by Title | $O(1)$ | Tìm kiếm tên bài hát tức thì. |
| **Main Queue** | `std::list<Song>` | Remove song | $O(N)$* | `std::list` cho phép xóa node ở giữa nhanh mà không cần dời bộ nhớ. |
| **Play Next** | `std::queue<Song>` | Enqueue/Dequeue | $O(1)$ | Cấu trúc FIFO chuẩn cho hàng đợi ưu tiên. |
| **History** | `std::stack<Song>` | Push/Pop | $O(1)$ | Cấu trúc LIFO chuẩn cho nút "Back". |
| **Shuffle Check** | `std::set<int>` | Check duplicate | $O(\log N)$ | Red-Black Tree giúp kiểm tra bài đã phát cực nhanh. |

*(Lưu ý: Remove trên List là $O(1)$ nếu có iterator, nhưng $O(N)$ nếu phải tìm bài hát để xóa).*

---

## 🧠 Algorithmic Logic Deep Dive

### 1. Smart Shuffle Algorithm (Cycle Shuffle)
Thuật toán đảm bảo không lặp lại bài hát (Shuffle without replacement):
1.  **Init:** Copy toàn bộ ID bài hát vào `vector` tạm -> Shuffle vector này.
2.  **Pick:** Lấy ID tiếp theo trong vector.
3.  **Check:** Kiểm tra ID trong `std::set<int> playedIDs`.
    * *Nếu chưa có:* Phát bài -> Thêm vào Set.
    * *Nếu có rồi:* Bỏ qua (Skip).
4.  **Reset:** Nếu `playedIDs.size() == totalSongs` -> Clear Set -> Re-shuffle Vector -> Bắt đầu chu kỳ mới.

### 2. BFS Recommendation (Smart Mix)
Sử dụng thuật toán tìm kiếm theo chiều rộng (Breadth-First Search) trên đồ thị bài hát:
1.  **Start Node:** Bài hát người dùng chọn (Seed Song).
2.  **Frontier:** Duyệt qua toàn bộ thư viện.
3.  **Neighbor Criteria:**
    * Là bài hát khác Seed Song.
    * Có `Artist == Seed.Artist` HOẶC `Album == Seed.Album`.
4.  **Action:** Thêm các bài thỏa mãn vào hàng đợi phát nhạc.

---

## 🔨 Build & Installation

### Prerequisites
* **C++ Compiler:** GCC 9.0+, Clang 10.0+, hoặc MSVC 2019+ (Hỗ trợ C++17).
* **Build Tool:** CMake 3.16+.

### Windows (MinGW/Visual Studio)
```powershell
# 1. Clone project
git clone [https://github.com/yourusername/MusicPlayer.git](https://github.com/yourusername/MusicPlayer.git)
cd MusicPlayer

# 2. Create Build Directory
mkdir build
cd build

# 3. Configure (Fixing std::byte conflict automatically handled in code)
cmake .. -G "MinGW Makefiles"

# 4. Build
cmake --build .

# 5. Run
.\MusicPlayer.exe