## Build and run

From the project root, compile with a C++14-compatible compiler:

```powershell
g++ -std=c++14 -Wall -Wextra -pedantic main\*.cpp model\*.cpp dal\repositories\*.cpp dal\file\*.cpp manager\*.cpp -o pbl2.exe
.\pbl2.exe
```
----.\run_gui.bat chạy gui
--.\qt_ui\build\PBL2_QtGUI.exe

The program creates its data files inside the `data/` directory in the current
working directory when you save and exit. Keep the `data/` folder
(`data/students.txt`, `data/courses.txt`, `data/curriculum.txt`, `data/sections.txt`,
`data/registrations.txt`, `data/semester.txt`, and `data/waitlist.txt`)
together when moving the saved data.

---

## Quan hệ giữa các Class & Cơ chế Liên kết bằng Con trỏ (OOP)

Dự án thiết kế tầng `model/` theo đúng chuẩn **Hướng đối tượng thuần túy (Pure OOP)**: thay vì chỉ lưu mã khóa ngoại dạng chuỗi (`maMon`, `maSV`, `maLopHP`), các thực thể trong bộ nhớ RAM được kết nối trực tiếp với nhau thông qua **mạng lưới con trỏ hai chiều**.

### 1. Tổng hợp các mối quan hệ giữa các lớp

```text
Person  <|───  Student  (1) <───> (*)  Registration  (*) <───> (1)  ClassSection  ◆───  Schedule
                                                                         │
                                                                    (*)  │  (1)
                                                                         ▼
                                                                       Course
```

| Quan hệ | Các lớp tham gia | Cách khai báo trong Code | Dùng con trỏ? | Bản chất OOP |
| :--- | :--- | :--- | :---: | :--- |
| **Inheritance (Kế thừa)** | `Student` kế thừa `Person` | `class Student : public Person` | Không | Quan hệ **IS-A**: Sinh viên là một con người, kế thừa `maNguoi`, `hoTen`, `soDienThoai`, `email`. |
| **Composition (Hợp thành)** | `ClassSection` sở hữu `Schedule` | `Schedule lichHoc;` | **Không** (lưu giá trị) | Quan hệ **sở hữu chặt (1–1)**: Lịch học gắn liền với đúng 1 lớp học phần, sinh ra và hủy cùng `ClassSection`. |
| **Aggregation / Association 2 chiều** | `Course` ↔ `ClassSection` | `Course`: `DoubleLinkedList<ClassSection*> dsLopHocPhan;`<br>`ClassSection`: `Course* monHoc;` | **Có (`*`)** | Quan hệ **chứa đựng lỏng (1–N)**: 1 môn học quản lý nhiều lớp học phần; khi hủy liên kết không làm mất đối tượng gốc trong Repository. |
| **Association Class (Lớp liên kết N–N)** | `Student` ↔ `Registration` ↔ `ClassSection` | `Registration`: `Student* sinhVien;`, `ClassSection* lopHocPhan;`<br>`Student` & `ClassSection`: `DoubleLinkedList<Registration*> dsDangKy;` | **Có (`*`)** | Giải quyết quan hệ **Nhiều – Nhiều (N–N)** giữa Sinh viên và Lớp học phần, đồng thời lưu thuộc tính phát sinh (`maDangKy`, `ngayDangKy`). |

---

### 2. Tại sao phải dùng Con trỏ (`*`) cho quan hệ giữa các Class?

1. **Đảm bảo một nguồn dữ liệu duy nhất (Single Source of Truth — Tránh lệch bản sao)**
   * Bản gốc của mọi thực thể nằm tập trung trong các `Repository` (`StudentRepository`, `CourseRepository`, `ClassSectionRepository`, `RegistrationRepository`).
   * Nếu `Course` lưu `DoubleLinkedList<ClassSection>` (theo giá trị), nó chỉ giữ bản sao tại thời điểm mới tạo (sĩ số = `0`). Khi sinh viên đăng ký làm tăng `soLuongDaDangKy` hoặc Admin đổi phòng/giảng viên, bản sao bên trong `Course` sẽ bị lệch dữ liệu cũ.
   * Khi lưu con trỏ `ClassSection*` và `Course*`, mọi nơi đều trỏ về **đúng 1 vùng nhớ gốc duy nhất** — thay đổi ở một nơi sẽ đồng bộ tức thì trên toàn hệ thống.

2. **Giải quyết phụ thuộc vòng khi biên dịch C++ (Circular Dependency)**
   * Các lớp có quan hệ hai chiều (`Course` chứa `ClassSection` và `ClassSection` chứa `Course`; `Student` chứa `Registration` và `Registration` chứa `Student`).
   * Trong C++, hai lớp không thể chứa trực tiếp đối tượng giá trị của nhau vì trình biên dịch không thể tính `sizeof()` (lỗi *incomplete type*). Dùng con trỏ (kích thước cố định 4/8 byte) kết hợp khai báo chuyển tiếp (`class ClassSection;`, `class Registration;`) giúp biên dịch hợp lệ và tách rời các file header.

3. **Tách biệt vòng đời giữa các thực thể**
   * Khi hủy một phiếu đăng ký (`Registration`), đối tượng `Student` và `ClassSection` vẫn phải tiếp tục tồn tại độc lập.
   * Con trỏ thể hiện đúng liên kết tham chiếu: `Course`, `Student`, `ClassSection` chỉ giữ địa chỉ liên kết và gỡ nút liên kết khi cần (`xoaLopHocPhan`, `xoaDangKy`), còn quyền cấp phát/giải phóng thực thể gốc thuộc về tầng `Repository`.

4. **Hỗ trợ trạng thái chưa liên kết (`nullptr`) khi nạp/ghi file**
   * Tham chiếu C++ (`T&`) không thể mang giá trị rỗng và không thể gán lại.
   * Với con trỏ, khi `FileManager` mới đọc dữ liệu thô từ các file `.txt` lên RAM, các con trỏ được khởi tạo an toàn ở `nullptr`. Ngay sau khi nạp xong, hàm `SystemManager::linkObjectReferences()` (`manager/system.cpp`) sẽ quét và tự động nối lại toàn bộ mạng lưới con trỏ 2 chiều giữa `Course` – `ClassSection` – `Registration` – `Student`.

5. **Truy xuất trực tiếp `O(1)` & An toàn địa chỉ nhờ `DoubleLinkedList`**
   * Thay vì phải cầm chuỗi `maSV` hay `maMon` đi tìm kiếm lại trong các kho dữ liệu mỗi lần hiển thị, tầng nghiệp vụ có thể đi thẳng qua con trỏ (`sec->getMonHoc()->getTenMon()`, `reg->getSinhVien()->getHoTen()`) trong thời gian **`O(1)`** và chỉ tốn 8 byte cho mỗi liên kết.
   * **Tính ổn định địa chỉ vùng nhớ**: Các `Repository` lưu trữ thực thể bằng danh sách liên kết đôi `DoubleLinkedList<T>` (cấp phát từng `NodeDLL` độc lập trên Heap, không cấp phát lại mảng như `std::vector`), nhờ đó địa chỉ của `Student*`, `Course*`, `ClassSection*`, `Registration*` **luôn cố định và không bị mất hiệu lực (dangling pointer)** khi thêm phần tử mới.

---

### 3. Cơ chế Sao chép An toàn (Copy Constructor & Rule of Three)

Vì `Student`, `Course` và `ClassSection` đều chứa `DoubleLinkedList<...*>` (mà `DoubleLinkedList` đã khóa phép sao chép nông mặc định `= delete` để tránh lỗi giải phóng vùng nhớ kép **Double-Free**), cả 3 lớp đều định nghĩa tường minh **Copy Constructor** và **`operator=`**:
* Khi tạo bản sao (ví dụ trả danh sách ra giao diện UI), đối tượng mới sẽ cấp phát các nút `NodeDLL` riêng của nó và chép sang các địa chỉ con trỏ liên kết (`cur->data`).
* Khi bản sao tạm thời bị hủy (`~ClassSection()`, `~Student()`, `~Course()`), nó chỉ dọn dẹp các nút `NodeDLL` của riêng nó mà không làm ảnh hưởng đến dữ liệu gốc trong `Repository`.


---

The default administrator account is `admin` with password `admin`. Each
student logs in with their student ID as both username and initial password.
When an administrator adds a student, the program creates that student's
account immediately. Student accounts are recreated from `data/students.txt` at
startup, so no separate account file is needed.

