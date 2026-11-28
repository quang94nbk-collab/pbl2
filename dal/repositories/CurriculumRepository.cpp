#include "CurriculumRepository.h"
#include "IRepository.h" // for utf8ToLower

string CurriculumRepository::toLower(string s) {
    return utf8ToLower(s);
}

bool CurriculumRepository::isWildcard(const string& val) {
    return val.empty() || toLower(val) == "chung";
}

bool CurriculumRepository::matchesFilterField(const string& entryVal, const string& filterVal) {
    return filterVal.empty() || isWildcard(entryVal) || toLower(entryVal) == toLower(filterVal);
}

bool CurriculumRepository::matchesStudentField(const string& entryVal, const string& studentVal) {
    return isWildcard(entryVal) || (!studentVal.empty() && toLower(entryVal) == toLower(studentVal));
}

bool CurriculumRepository::matchesSemesterForRegistration(int curriculumHK, int targetHK) {
    if (targetHK == 0 || curriculumHK == 0) return true;
    return (curriculumHK == targetHK) ||
           (targetHK == 1 && curriculumHK % 2 == 1) ||
           (targetHK == 2 && curriculumHK % 2 == 0);
}

bool CurriculumRepository::add(const CurriculumCourse& item) {
    if (item.getMaMon().empty() || item.getHocKy() < 0 || item.getHocKy() > 10) {
        return false;
    }
    if (exists(item.getMaMon(), item.getKhoa(), item.getKhoaHoc(), item.getNganhHoc(), item.getHocKy())) {
        return false;
    }
    curriculumList.pushBack(item);
    return true;
}

bool CurriculumRepository::remove(const string& maMon, const string& khoa,
                                  const string& khoaHoc, const string& nganhHoc, int hocKy) {
    auto cur = curriculumList.getHead();
    while (cur != nullptr) {
        const CurriculumCourse& c = cur->data;
        if (c.getMaMon() == maMon &&
            toLower(c.getKhoa()) == toLower(khoa) &&
            toLower(c.getKhoaHoc()) == toLower(khoaHoc) &&
            toLower(c.getNganhHoc()) == toLower(nganhHoc) &&
            c.getHocKy() == hocKy) {
            curriculumList.eraseNode(cur);
            return true;
        }
        cur = cur->next;
    }
    return false;
}

int CurriculumRepository::removeByCourse(const string& maMon) {
    int removed = 0;
    auto cur = curriculumList.getHead();
    while (cur != nullptr) {
        auto next = cur->next;
        if (cur->data.getMaMon() == maMon) {
            curriculumList.eraseNode(cur);
            removed++;
        }
        cur = next;
    }
    return removed;
}

bool CurriculumRepository::exists(const string& maMon, const string& khoa,
                                  const string& khoaHoc, const string& nganhHoc, int hocKy) const {
    auto cur = curriculumList.getHead();
    while (cur != nullptr) {
        const CurriculumCourse& c = cur->data;
        if (c.getMaMon() == maMon &&
            toLower(c.getKhoa()) == toLower(khoa) &&
            toLower(c.getKhoaHoc()) == toLower(khoaHoc) &&
            toLower(c.getNganhHoc()) == toLower(nganhHoc) &&
            c.getHocKy() == hocKy) {
            return true;
        }
        cur = cur->next;
    }
    return false;
}

bool CurriculumRepository::hasEntriesForCourse(const string& maMon) const {
    auto cur = curriculumList.getHead();
    while (cur != nullptr) {
        if (cur->data.getMaMon() == maMon) return true;
        cur = cur->next;
    }
    return false;
}

CurriculumCourse* CurriculumRepository::findMutable(const string& maMon, const string& khoa,
                                                    const string& khoaHoc, const string& nganhHoc, int hocKy) {
    auto cur = curriculumList.getHead();
    while (cur != nullptr) {
        const CurriculumCourse& c = cur->data;
        if (c.getMaMon() == maMon &&
            toLower(c.getKhoa()) == toLower(khoa) &&
            toLower(c.getKhoaHoc()) == toLower(khoaHoc) &&
            toLower(c.getNganhHoc()) == toLower(nganhHoc) &&
            c.getHocKy() == hocKy) {
            return &(cur->data);
        }
        cur = cur->next;
    }
    return nullptr;
}

void CurriculumRepository::filter(const string& khoa, const string& khoaHoc,
                                  const string& nganh, int hocKy,
                                  DoubleLinkedList<CurriculumCourse>& outResults) const {
    outResults.clear();
    auto cur = curriculumList.getHead();
    while (cur != nullptr) {
        const CurriculumCourse& c = cur->data;
        bool mK  = matchesFilterField(c.getKhoa(), khoa);
        bool mKH = matchesFilterField(c.getKhoaHoc(), khoaHoc);
        bool mNg = matchesFilterField(c.getNganhHoc(), nganh);
        bool mHK = (hocKy == 0) || (c.getHocKy() == 0) || (c.getHocKy() == hocKy);
        if (mK && mKH && mNg && mHK) {
            outResults.pushBack(c);
        }
        cur = cur->next;
    }
}

int CurriculumRepository::getMatchingCourses(const string& svKhoa, const string& svKhoaHoc,
                                             const string& svNganh, int hocKy,
                                             string outIDs[], int maxOut) const {
    int count = 0;
    auto cur = curriculumList.getHead();
    while (cur != nullptr) {
        const CurriculumCourse& c = cur->data;
        if (matchesSemesterForRegistration(c.getHocKy(), hocKy)) {
            bool mK  = isWildcard(c.getKhoa())     || svKhoa.empty()    || toLower(svKhoa)    == toLower(c.getKhoa());
            bool mKH = isWildcard(c.getKhoaHoc())  || svKhoaHoc.empty() || toLower(svKhoaHoc) == toLower(c.getKhoaHoc());
            bool mNg = isWildcard(c.getNganhHoc()) || svNganh.empty()   || toLower(svNganh)   == toLower(c.getNganhHoc());
            if (mK && mKH && mNg) {
                bool dup = false;
                for (int i = 0; i < count; ++i) {
                    if (outIDs[i] == c.getMaMon()) {
                        dup = true;
                        break;
                    }
                }
                if (!dup && count < maxOut) {
                    outIDs[count++] = c.getMaMon();
                }
            }
        }
        cur = cur->next;
    }
    return count;
}

bool CurriculumRepository::isStudentEligible(const string& maMon,
                                             const string& svKhoa,
                                             const string& svKhoaHoc,
                                             const string& svNganh,
                                             int sectionHocKy,
                                             bool checkSemester,
                                             string* outReason,
                                             bool* outWrongSemester) const {
    if (outWrongSemester != nullptr) *outWrongSemester = false;
    if (!hasEntriesForCourse(maMon)) {
        return true;
    }

    bool matchedScopeAnySemester = false;
    string scopeMismatchMsg = "";

    auto cur = curriculumList.getHead();
    while (cur != nullptr) {
        const CurriculumCourse& item = cur->data;
        if (item.getMaMon() == maMon) {
            bool mK  = matchesStudentField(item.getKhoa(), svKhoa);
            bool mKH = matchesStudentField(item.getKhoaHoc(), svKhoaHoc);
            bool mNg = matchesStudentField(item.getNganhHoc(), svNganh);

            if (mK && mKH && mNg) {
                matchedScopeAnySemester = true;
                if (!checkSemester || matchesSemesterForRegistration(item.getHocKy(), sectionHocKy)) {
                    return true;
                }
            } else if (scopeMismatchMsg.empty()) {
                if (!mK) {
                    scopeMismatchMsg = "Mon hoc thuoc khung chuong trinh Khoa '" + item.getKhoa() +
                                       "' (Khoa cua sinh vien: '" + (svKhoa.empty() ? "Chua cap nhat" : svKhoa) + "')";
                } else if (!mKH) {
                    scopeMismatchMsg = "Mon hoc ap dung cho Khoa hoc '" + item.getKhoaHoc() +
                                       "' (Khoa hoc cua sinh vien: '" + (svKhoaHoc.empty() ? "Chua cap nhat" : svKhoaHoc) + "')";
                } else {
                    scopeMismatchMsg = "Mon hoc ap dung cho Nganh '" + item.getNganhHoc() +
                                       "' (Nganh cua sinh vien: '" + (svNganh.empty() ? "Chua cap nhat" : svNganh) + "')";
                }
            }
        }
        cur = cur->next;
    }

    if (outWrongSemester != nullptr) {
        *outWrongSemester = matchedScopeAnySemester;
    }
    if (outReason != nullptr) {
        if (matchedScopeAnySemester) {
            *outReason = "Mon hoc '" + maMon + "' trong khung chuong trinh cua ban khong mo cho Hoc ky " +
                         to_string(sectionHocKy);
        } else {
            *outReason = scopeMismatchMsg.empty()
                             ? ("Mon hoc '" + maMon + "' khong nam trong khung chuong trinh cua sinh vien")
                             : scopeMismatchMsg;
        }
    }
    return false;
}

bool CurriculumRepository::matchesStudentForSection(const string& maMon,
                                                    const string& svKhoa,
                                                    const string& svKhoaHoc,
                                                    const string& svNganh,
                                                    int sectionHocKy,
                                                    string& outSampleKhoa,
                                                    string& outSampleKhoaHoc,
                                                    string& outSampleNganh) const {
    if (!hasEntriesForCourse(maMon)) {
        return true;
    }

    auto cur = curriculumList.getHead();
    while (cur != nullptr) {
        const CurriculumCourse& item = cur->data;
        if (item.getMaMon() == maMon) {
            bool mK  = isWildcard(item.getKhoa())     || svKhoa.empty()    || toLower(item.getKhoa())     == toLower(svKhoa);
            bool mKH = isWildcard(item.getKhoaHoc())  || svKhoaHoc.empty() || toLower(item.getKhoaHoc())  == toLower(svKhoaHoc);
            bool mNg = isWildcard(item.getNganhHoc()) || svNganh.empty()   || toLower(item.getNganhHoc()) == toLower(svNganh);
            bool mHK = matchesSemesterForRegistration(item.getHocKy(), sectionHocKy);
            if (mK && mKH && mNg && mHK) {
                if (outSampleKhoa.empty()     && !isWildcard(item.getKhoa()))     outSampleKhoa = item.getKhoa();
                if (outSampleKhoaHoc.empty()  && !isWildcard(item.getKhoaHoc()))  outSampleKhoaHoc = item.getKhoaHoc();
                if (outSampleNganh.empty() && !isWildcard(item.getNganhHoc())) outSampleNganh = item.getNganhHoc();
                return true;
            }
        }
        cur = cur->next;
    }
    return false;
}

DoubleLinkedList<CurriculumCourse>& CurriculumRepository::getList() {
    return curriculumList;
}

const DoubleLinkedList<CurriculumCourse>& CurriculumRepository::getList() const {
    return curriculumList;
}

void CurriculumRepository::clear() {
    curriculumList.clear();
}
