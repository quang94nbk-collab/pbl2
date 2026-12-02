#ifndef COURSE_SERVICE_H
#define COURSE_SERVICE_H

#include <string>
#include "../DSA/DoublyLinkedList.h"
#include "../model/course.h"
#include "../model/curriculumcourse.h"
#include "../model/dtos.h"

class CourseRepository;
class CurriculumRepository;
class ClassSectionRepository;

class CourseService {
private:
    CourseRepository&       courseRepo;
    CurriculumRepository&   curriculumRepo;
    ClassSectionRepository& sectionRepo;

    template <typename T>
    static void copyList(const DoubleLinkedList<T>& src, DoubleLinkedList<T>& dst);
    CurriculumCourseInfo buildCurriculumInfo(const CurriculumCourse& item) const;

public:
    CourseService(CourseRepository& cRepo,
                  CurriculumRepository& currRepo,
                  ClassSectionRepository& csRepo);

    bool addCourse(const Course& c);
    bool deleteCourse(const std::string& maMon, std::string* outMessage = nullptr);
    Course* findCourse(const std::string& maMon);
    const Course* findCourse(const std::string& maMon) const;
    void getAllCourses(DoubleLinkedList<Course>& outList) const;
    void searchCourses(const std::string& kw, DoubleLinkedList<Course>& outList) const;

    // Quan ly Khung chuong trinh dao tao (CurriculumCourse)
    bool addCurriculumCourse(const CurriculumCourse& item);
    bool removeCurriculumCourse(const std::string& maMon, const std::string& khoa,
                                const std::string& khoaHoc, const std::string& nganhHoc, int hocKy);
    bool hasCurriculumForCourse(const std::string& maMon) const;
    void getAllCurriculumCourses(DoubleLinkedList<CurriculumCourseInfo>& outList) const;
    void filterCurriculum(const std::string& khoa, const std::string& khoaHoc,
                          const std::string& nganh, int hocKy,
                          DoubleLinkedList<CurriculumCourseInfo>& outList) const;
};

#endif // COURSE_SERVICE_H
