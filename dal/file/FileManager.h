#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <string>
#include "../repositories/StudentRepository.h"
#include "../repositories/CourseRepository.h"
#include "../repositories/CurriculumRepository.h"
#include "../repositories/ClassSectionRepository.h"
#include "../repositories/RegistrationRepository.h"

using namespace std;

// ============================================================
//  FileManager - Thuoc tang Storage / Persistence (File I/O)
//  Chiu trach nhiem doc/ghi du lieu tu cac tep van ban vao cac Repository
// ============================================================
class FileManager {
private:
    const string dataDir = "data";
    const string studentFile = "data/students.txt";
    const string courseFile = "data/courses.txt";
    const string curriculumFile = "data/curriculum.txt";
    const string sectionFile = "data/sections.txt";
    const string registrationFile = "data/registrations.txt";
    const string semesterFile = "data/semester.txt";
    const string waitlistFile = "data/waitlist.txt";

    bool ensureDataDir(string& error) const;
    bool loadSemester(int& currentSemester, string& error) const;
    bool saveSemester(int currentSemester, string& error) const;
    bool loadStudents(StudentRepository& studentRepo, string& error) const;
    bool loadCourses(CourseRepository& courseRepo, string& error) const;
    bool loadCurriculum(CurriculumRepository& curriculumRepo, const CourseRepository& courseRepo, string& error) const;
    bool loadSections(ClassSectionRepository& sectionRepo, const CourseRepository& courseRepo, string& error) const;
    bool loadRegistrations(RegistrationRepository& registrationRepo,
                           const StudentRepository& studentRepo,
                           ClassSectionRepository& sectionRepo,
                           string& error) const;
    bool loadWaitlists(ClassSectionRepository& sectionRepo, string& error) const;
    bool saveWaitlists(const ClassSectionRepository& sectionRepo, string& error) const;

public:
    bool loadAllData(StudentRepository& studentRepo,
                     CourseRepository& courseRepo,
                     CurriculumRepository& curriculumRepo,
                     ClassSectionRepository& sectionRepo,
                     RegistrationRepository& registrationRepo,
                     int& currentSemester,
                     string& error) const;

    bool saveAllData(const StudentRepository& studentRepo,
                     const CourseRepository& courseRepo,
                     const CurriculumRepository& curriculumRepo,
                     const ClassSectionRepository& sectionRepo,
                     const RegistrationRepository& registrationRepo,
                     int currentSemester,
                     string& error) const;
};

#endif // FILEMANAGER_H
