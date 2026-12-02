#include "CourseService.h"
#include "../dal/repositories/CourseRepository.h"
#include "../dal/repositories/CurriculumRepository.h"
#include "../dal/repositories/ClassSectionRepository.h"

template <typename T>
void CourseService::copyList(const DoubleLinkedList<T>& src, DoubleLinkedList<T>& dst) {
    dst.clear();
    auto cur = src.getHead();
    while (cur != nullptr) {
        dst.pushBack(cur->data);
        cur = cur->next;
    }
}

CourseService::CourseService(CourseRepository& cRepo,
                             CurriculumRepository& currRepo,
                             ClassSectionRepository& csRepo)
    : courseRepo(cRepo), curriculumRepo(currRepo), sectionRepo(csRepo) {}

CurriculumCourseInfo CourseService::buildCurriculumInfo(const CurriculumCourse& item) const {
    CurriculumCourseInfo info;
    info.maMon = item.getMaMon();
    const Course* c = item.getMonHoc() ? item.getMonHoc() : courseRepo.findById(item.getMaMon());
    info.tenMon = c ? c->getTenMon() : item.getMaMon();
    info.soTinChi = c ? c->getSoTinChi() : 0;
    info.khoaQuanLy = c ? c->getKhoaQuanLy() : "";
    info.khoa = item.getKhoa();
    info.khoaHoc = item.getKhoaHoc();
    info.nganhHoc = item.getNganhHoc();
    info.hocKy = item.getHocKy();
    return info;
}

bool CourseService::addCourse(const Course& c) {
    return courseRepo.add(c);
}

bool CourseService::deleteCourse(const std::string& maMon, std::string* outMessage) {
    Course* c = findCourse(maMon);
    if (c != nullptr) {
        if (!courseRepo.canRemoveCourse(c, outMessage)) {
            return false;
        }
    } else {
        if (!courseRepo.canRemoveCourse(maMon, sectionRepo, outMessage)) {
            return false;
        }
    }
    curriculumRepo.removeByCourse(maMon);
    return courseRepo.remove(maMon);
}

Course* CourseService::findCourse(const std::string& maMon) {
    return courseRepo.findById(maMon);
}

const Course* CourseService::findCourse(const std::string& maMon) const {
    return courseRepo.findById(maMon);
}

void CourseService::getAllCourses(DoubleLinkedList<Course>& outList) const {
    copyList(courseRepo.getList(), outList);
}

void CourseService::searchCourses(const std::string& kw, DoubleLinkedList<Course>& outList) const {
    courseRepo.search(kw, outList);
}

bool CourseService::addCurriculumCourse(const CurriculumCourse& item) {
    Course* c = courseRepo.findById(item.getMaMon());
    if (c == nullptr) return false;
    CurriculumCourse toAdd = item;
    toAdd.setMonHoc(c);
    return curriculumRepo.add(toAdd);
}

bool CourseService::removeCurriculumCourse(const std::string& maMon, const std::string& khoa,
                                           const std::string& khoaHoc, const std::string& nganhHoc, int hocKy) {
    return curriculumRepo.remove(maMon, khoa, khoaHoc, nganhHoc, hocKy);
}

bool CourseService::hasCurriculumForCourse(const std::string& maMon) const {
    return curriculumRepo.hasEntriesForCourse(maMon);
}

void CourseService::getAllCurriculumCourses(DoubleLinkedList<CurriculumCourseInfo>& outList) const {
    outList.clear();
    auto cur = curriculumRepo.getList().getHead();
    while (cur != nullptr) {
        outList.pushBack(buildCurriculumInfo(cur->data));
        cur = cur->next;
    }
}

void CourseService::filterCurriculum(const std::string& khoa, const std::string& khoaHoc,
                                     const std::string& nganh, int hocKy,
                                     DoubleLinkedList<CurriculumCourseInfo>& outList) const {
    outList.clear();
    DoubleLinkedList<CurriculumCourse> matches;
    curriculumRepo.filter(khoa, khoaHoc, nganh, hocKy, matches);
    auto cur = matches.getHead();
    while (cur != nullptr) {
        outList.pushBack(buildCurriculumInfo(cur->data));
        cur = cur->next;
    }
}
