#include "CourseRepository.h"
#include "ClassSectionRepository.h"

NodeDLL<Course>* CourseRepository::getLastNode() const {
    auto cur = courseList.getHead();
    NodeDLL<Course>* tail = nullptr;
    while (cur != nullptr) { tail = cur; cur = cur->next; }
    return tail;
}

string CourseRepository::toLower(string s) {
    return utf8ToLower(s);
}

bool CourseRepository::add(const Course& course) {
    if (course.getMaMon().empty() || course.getSoTinChi() < 0 ||
        courseTable.search(course.getMaMon()))
        return false;
    courseList.pushBack(course);
    courseTable.insert(course.getMaMon(), getLastNode());
    return true;
}

bool CourseRepository::remove(const string& maMon) {
    NodeDLL<Course>* node = nullptr;
    if (!courseTable.get(maMon, node)) return false;
    courseList.eraseNode(node);
    courseTable.erase(maMon);
    return true;
}

Course* CourseRepository::findById(const string& maMon) {
    NodeDLL<Course>* node = nullptr;
    if (courseTable.get(maMon, node)) return &(node->data);
    return nullptr;
}

const Course* CourseRepository::findById(const string& maMon) const {
    NodeDLL<Course>* node = nullptr;
    if (courseTable.get(maMon, node)) return &(node->data);
    return nullptr;
}

bool CourseRepository::exists(const string& maMon) const {
    return courseTable.search(maMon);
}

void CourseRepository::search(const string& keyword, DoubleLinkedList<Course>& outResults) const {
    outResults.clear();
    string kw = toLower(keyword);
    auto cur = courseList.getHead();
    while (cur != nullptr) {
        string id     = toLower(cur->data.getMaMon());
        string ten    = toLower(cur->data.getTenMon());
        string khoaQL = toLower(cur->data.getKhoaQuanLy());
        if (id.find(kw) != string::npos || ten.find(kw) != string::npos ||
            khoaQL.find(kw) != string::npos) {
            outResults.pushBack(cur->data);
        }
        cur = cur->next;
    }
}

bool CourseRepository::canRemoveCourse(const Course* course, string* outMessage) const {
    if (!course) return true;
    if (course->getSoLopHocPhan() > 0) {
        if (outMessage != nullptr) {
            *outMessage = "Khong the xoa: Mon hoc '" + course->getTenMon() + "' dang co " +
                          to_string(course->getSoLopHocPhan()) + " lop hoc phan truc thuoc. Vui long xoa cac lop hoc phan truoc!";
        }
        return false;
    }
    return true;
}

bool CourseRepository::canRemoveCourse(const string& maMon, const ClassSectionRepository& sectionRepo, string* outMessage) const {
    const Course* c = findById(maMon);
    if (c != nullptr) {
        return canRemoveCourse(c, outMessage);
    }
    auto cur = sectionRepo.getList().getHead();
    while (cur != nullptr) {
        if (cur->data.getMaMon() == maMon) {
            if (outMessage != nullptr) {
                *outMessage = "Khong the xoa: Lop hoc phan '" + cur->data.getMaLopHP() +
                              "' dang thuoc mon nay. Vui long xoa lop hoc phan truoc!";
            }
            return false;
        }
        cur = cur->next;
    }
    return true;
}

const DoubleLinkedList<Course>& CourseRepository::getList() const {
    return courseList;
}

void CourseRepository::clear() {
    courseTable.clear();
    courseList.clear();
}
