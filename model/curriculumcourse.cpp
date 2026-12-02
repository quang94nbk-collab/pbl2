#include "curriculumcourse.h"
#include "course.h"

CurriculumCourse::CurriculumCourse()
    : maMon(""), monHoc(nullptr), khoa(""), khoaHoc(""), nganhHoc(""), hocKy(1) {}

CurriculumCourse::CurriculumCourse(string ma, string k, string kh, string ng, int hk)
    : maMon(ma), monHoc(nullptr), khoa(k), khoaHoc(kh), nganhHoc(ng),
      hocKy((hk >= 0 && hk <= 10) ? hk : 1) {}

CurriculumCourse::CurriculumCourse(Course* course, string k, string kh, string ng, int hk)
    : maMon(course ? course->getMaMon() : ""), monHoc(course),
      khoa(k), khoaHoc(kh), nganhHoc(ng),
      hocKy((hk >= 0 && hk <= 10) ? hk : 1) {}

string CurriculumCourse::getMaMon() const { return maMon; }
Course* CurriculumCourse::getMonHoc() const { return monHoc; }
string CurriculumCourse::getKhoa() const { return khoa; }
string CurriculumCourse::getKhoaHoc() const { return khoaHoc; }
string CurriculumCourse::getNganhHoc() const { return nganhHoc; }
int CurriculumCourse::getHocKy() const { return hocKy; }

void CurriculumCourse::setMaMon(string ma) { maMon = ma; }

void CurriculumCourse::setMonHoc(Course* course) {
    monHoc = course;
    if (course != nullptr && maMon.empty()) {
        maMon = course->getMaMon();
    }
}

void CurriculumCourse::setKhoa(string k) { khoa = k; }
void CurriculumCourse::setKhoaHoc(string kh) { khoaHoc = kh; }
void CurriculumCourse::setNganhHoc(string ng) { nganhHoc = ng; }

bool CurriculumCourse::setHocKy(int hk) {
    if (hk >= 0 && hk <= 10) {
        hocKy = hk;
        return true;
    }
    return false;
}

bool CurriculumCourse::operator==(const CurriculumCourse& other) const {
    return maMon == other.maMon &&
           khoa == other.khoa &&
           khoaHoc == other.khoaHoc &&
           nganhHoc == other.nganhHoc &&
           hocKy == other.hocKy;
}
