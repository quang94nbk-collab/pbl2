#ifndef course_h
#define course_h

#include <string>
#include "../DSA/DoublyLinkedList.h"

using namespace std;

class ClassSection;

// ============================================================
//  Course - Lop dai dien cho Mon hoc (thong tin ban chat mon hoc)
//  Quan he:
//    - Course HAS-MANY ClassSection (Aggregation: Chua dung - Huong 2)
//      Mot mon hoc quan ly danh sach cac lop hoc phan truc thuoc.
//    - Phan bo theo Khoa / Khoa hoc / Nganh / Hoc ky duoc tach sang
//      lop trung gian CurriculumCourse (Khung chuong trinh dao tao).
// ============================================================
class Course {
private:
    string maMon;
    string tenMon;
    int soTinChi;
    string khoaQuanLy; // Khoa phu trach mon hoc (VD: Khoa Toan, CNTT, CoKhi)

    // Huong 2: Quan he Aggregation - Mon hoc chua danh sach cac Lop hoc phan
    DoubleLinkedList<ClassSection*> dsLopHocPhan;

public:
    Course();
    Course(string ma, string ten, int tinChi, string khoaQL = "");
    Course(const Course& other);
    Course& operator=(const Course& other);
    ~Course();

    string getMaMon() const;
    string getTenMon() const;
    int getSoTinChi() const;
    string getKhoaQuanLy() const;

    void setMaMon(string ma);
    void setTenMon(string ten);
    bool setSoTinChi(int tinChi);
    void setKhoaQuanLy(string khoaQL);

    // Cac phuong thuc quan ly danh sach Lop hoc phan (Aggregation)
    void themLopHocPhan(ClassSection* sec);
    bool xoaLopHocPhan(ClassSection* sec);
    const DoubleLinkedList<ClassSection*>& getDanhSachLopHP() const;
    int getSoLopHocPhan() const;
    void clearDanhSachLopHP();

    bool operator==(const Course& other) const;
};

#endif
