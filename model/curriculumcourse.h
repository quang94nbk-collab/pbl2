#ifndef CURRICULUM_COURSE_H
#define CURRICULUM_COURSE_H

#include <string>

using namespace std;

class Course;

// ============================================================
//  CurriculumCourse - Bang trung gian Khung chuong trinh dao tao
//  Gan mot Mon hoc (Course) vao mot (Khoa, Khoa hoc, Nganh, Hoc ky).
//  Cho phep 1 mon hoc (VD: Giai tich 1) xuat hien o nhieu nganh/khoa/ky khac nhau.
// ============================================================
class CurriculumCourse {
private:
    string  maMon;
    Course* monHoc;     // Con tro OOP toi Course tuong ung (nullable neu chua link)
    string  khoa;       // VD: "CNTT", "CoKhi", "Chung" hoac "" (Tat ca)
    string  khoaHoc;    // VD: "K23", "K25", "Chung" hoac "" (Tat ca)
    string  nganhHoc;   // VD: "CNTT", "CDT", "Chung" hoac "" (Tat ca)
    int     hocKy;      // 1..10 hoac 0 (ap dung cho moi hoc ky)

public:
    CurriculumCourse();
    CurriculumCourse(string maMon, string k = "", string kh = "", string ng = "", int hk = 1);
    CurriculumCourse(Course* course, string k = "", string kh = "", string ng = "", int hk = 1);

    string  getMaMon() const;
    Course* getMonHoc() const;
    string  getKhoa() const;
    string  getKhoaHoc() const;
    string  getNganhHoc() const;
    int     getHocKy() const;

    void setMaMon(string ma);
    void setMonHoc(Course* course);
    void setKhoa(string k);
    void setKhoaHoc(string kh);
    void setNganhHoc(string ng);
    bool setHocKy(int hk);

    bool operator==(const CurriculumCourse& other) const;
};

#endif // CURRICULUM_COURSE_H
