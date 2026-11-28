#ifndef CURRICULUM_REPOSITORY_H
#define CURRICULUM_REPOSITORY_H

#include "../../DSA/DoublyLinkedList.h"
#include "../../model/curriculumcourse.h"
#include <string>
using namespace std;

// ============================================================
//  CurriculumRepository - Luu tru va truy van Khung chuong trinh dao tao
// ============================================================
class CurriculumRepository {
private:
    DoubleLinkedList<CurriculumCourse> curriculumList;

    static string toLower(string s);
    static bool isWildcard(const string& val);
    static bool matchesFilterField(const string& entryVal, const string& filterVal);
    static bool matchesStudentField(const string& entryVal, const string& studentVal);
    static bool matchesSemesterForRegistration(int curriculumHK, int targetHK);

public:
    bool add(const CurriculumCourse& item);
    bool remove(const string& maMon, const string& khoa,
                const string& khoaHoc, const string& nganhHoc, int hocKy);
    int  removeByCourse(const string& maMon);
    bool exists(const string& maMon, const string& khoa,
                const string& khoaHoc, const string& nganhHoc, int hocKy) const;
    bool hasEntriesForCourse(const string& maMon) const;

    CurriculumCourse* findMutable(const string& maMon, const string& khoa,
                                  const string& khoaHoc, const string& nganhHoc, int hocKy);

    void filter(const string& khoa, const string& khoaHoc,
                const string& nganh, int hocKy,
                DoubleLinkedList<CurriculumCourse>& outResults) const;

    int getMatchingCourses(const string& svKhoa, const string& svKhoaHoc,
                           const string& svNganh, int hocKy,
                           string outIDs[], int maxOut) const;

    // Kiem tra sinh vien co du dieu kien dang ky mon maMon trong hoc ky sectionHocKy hay khong.
    // Neu mon chua gan vao bat ky khung chuong trinh nao -> mac dinh cho phep.
    bool isStudentEligible(const string& maMon,
                           const string& svKhoa,
                           const string& svKhoaHoc,
                           const string& svNganh,
                           int sectionHocKy,
                           bool checkSemester,
                           string* outReason = nullptr,
                           bool* outWrongSemester = nullptr) const;

    // Kiem tra sinh vien co khop voi it nhat 1 muc khung chuong trinh cua mon nay (dung cho filter nhom).
    bool matchesStudentForSection(const string& maMon,
                                  const string& svKhoa,
                                  const string& svKhoaHoc,
                                  const string& svNganh,
                                  int sectionHocKy,
                                  string& outSampleKhoa,
                                  string& outSampleKhoaHoc,
                                  string& outSampleNganh) const;

    DoubleLinkedList<CurriculumCourse>& getList();
    const DoubleLinkedList<CurriculumCourse>& getList() const;
    void clear();
};

#endif // CURRICULUM_REPOSITORY_H
