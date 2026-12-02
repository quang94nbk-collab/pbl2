#include "FileManager.h"
#include <cerrno>
#include <fstream>
#include <iomanip>
#include <sstream>
#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#endif

bool FileManager::ensureDataDir(string& error) const {
    errno = 0;
#ifdef _WIN32
    int res = _mkdir(dataDir.c_str());
#else
    int res = mkdir(dataDir.c_str(), 0755);
#endif
    if (res != 0 && errno != EEXIST) {
        error = "Khong tao duoc thu muc luu du lieu: " + dataDir;
        return false;
    }
    return true;
}


bool FileManager::loadSemester(int& currentSemester, string& error) const {
    errno = 0;
    ifstream file(semesterFile.c_str());
    if (!file.is_open()) {
        if (errno == ENOENT) {
            return true;
        }
        error = "Khong mo duoc tep " + semesterFile;
        return false;
    }
    int sem = 1;
    if (file >> sem) {
        if (sem == 1 || sem == 2) {
            currentSemester = sem;
        } else if (sem > 2 && sem <= 10) {
            currentSemester = (sem % 2 == 0) ? 2 : 1;
        }
    }
    if (file.bad()) {
        error = "Loi khi doc tep " + semesterFile;
        return false;
    }
    return true;
}

bool FileManager::saveSemester(int currentSemester, string& error) const {
    ofstream file(semesterFile.c_str());
    if (!file) {
        error = "Khong mo duoc tep " + semesterFile + " de ghi.";
        return false;
    }
    file << currentSemester << '\n';
    return true;
}

bool FileManager::loadStudents(StudentRepository& studentRepo, string& error) const {
    errno = 0;
    ifstream file(studentFile.c_str());
    if (!file.is_open()) {
        if (errno == ENOENT) {
            return true;
        }
        error = "Khong mo duoc tep " + studentFile;
        return false;
    }

    string line;
    while (getline(file, line)) {
        if (line.empty() || line.find_first_not_of(" \t\r\n") == string::npos) continue;
        istringstream row(line);
        string id, name, phone, email, className, major;
        if (!(row >> quoted(id) >> quoted(name) >> quoted(phone) >>
              quoted(email) >> quoted(className) >> quoted(major))) {
            error = "Du lieu sinh vien khong hop le.";
            return false;
        }
        string khoa = "";
        string khoaHoc = "";
        int soKiDaHoc = 0;
        if (row >> quoted(khoa) >> quoted(khoaHoc)) {
            if (row >> soKiDaHoc) {
            }
        }
        if (!studentRepo.add(Student(id, name, phone, email, className, major, khoa, khoaHoc, soKiDaHoc))) {
            error = "Khong the nap sinh vien: " + id;
            return false;
        }
    }
    if (file.bad()) {
        error = "Loi khi doc tep " + studentFile;
        return false;
    }
    return true;
}

bool FileManager::loadCourses(CourseRepository& courseRepo, string& error) const {
    errno = 0;
    ifstream file(courseFile.c_str());
    if (!file.is_open()) {
        if (errno == ENOENT) {
            return true;
        }
        error = "Khong mo duoc tep " + courseFile;
        return false;
    }

    string line;
    while (getline(file, line)) {
        if (line.empty() || line.find_first_not_of(" \t\r\n") == string::npos) continue;
        istringstream row(line);
        string id, name;
        int credits;
        if (!(row >> quoted(id) >> quoted(name) >> credits)) {
            error = "Du lieu mon hoc khong hop le.";
            return false;
        }
        string khoaQL = "";
        if (row >> quoted(khoaQL)) {
        }
        if (!courseRepo.add(Course(id, name, credits, khoaQL))) {
            error = "Khong the nap mon hoc: " + id;
            return false;
        }
    }
    if (file.bad()) {
        error = "Loi khi doc tep " + courseFile;
        return false;
    }
    return true;
}

bool FileManager::loadCurriculum(CurriculumRepository& curriculumRepo,
                                 const CourseRepository& courseRepo,
                                 string& error) const {
    errno = 0;
    ifstream file(curriculumFile.c_str());
    if (!file.is_open()) {
        if (errno == ENOENT) {
            return true;
        }
        error = "Khong mo duoc tep " + curriculumFile;
        return false;
    }

    string line;
    while (getline(file, line)) {
        if (line.empty() || line.find_first_not_of(" \t\r\n") == string::npos) continue;
        istringstream row(line);
        string maMon, khoa, khoaHoc, nganh;
        int hocKy = 1;
        if (!(row >> quoted(maMon) >> quoted(khoa) >> quoted(khoaHoc) >> quoted(nganh) >> hocKy)) {
            error = "Du lieu khung chuong trinh khong hop le.";
            return false;
        }
        if (!courseRepo.exists(maMon)) {
            continue;
        }
        curriculumRepo.add(CurriculumCourse(maMon, khoa, khoaHoc, nganh, hocKy));
    }
    if (file.bad()) {
        error = "Loi khi doc tep " + curriculumFile;
        return false;
    }
    return true;
}


bool FileManager::loadSections(ClassSectionRepository& sectionRepo,
                              const CourseRepository& courseRepo,
                              string& error) const {
    errno = 0;
    ifstream file(sectionFile.c_str());
    if (!file.is_open()) {
        if (errno == ENOENT) {
            return true;
        }
        error = "Khong mo duoc tep " + sectionFile;
        return false;
    }

    string line;
    while (getline(file, line)) {
        if (line.empty() || line.find_first_not_of(" \t\r\n") == string::npos) continue;
        istringstream row(line);
        string id, courseID, instructor, day, room;
        int startPeriod, endPeriod, capacity;
        if (!(row >> quoted(id) >> quoted(courseID) >>
              quoted(instructor) >> quoted(day) >> startPeriod >>
              endPeriod >> quoted(room) >> capacity)) {
            error = "Du lieu lop hoc phan khong hop le.";
            return false;
        }
        int hocKy = 1;
        string nhomLopHP = "";
        if (row >> hocKy) {
            if (row >> quoted(nhomLopHP)) {
            }
        }
        ClassSection section(id, courseID, instructor, day, startPeriod,
                             endPeriod, room, capacity, hocKy, nhomLopHP);
        if (!courseRepo.exists(courseID) || !sectionRepo.add(section)) {
            error = "Khong the nap lop hoc phan: " + id;
            return false;
        }
    }
    if (file.bad()) {
        error = "Loi khi doc tep " + sectionFile;
        return false;
    }
    return true;
}

bool FileManager::loadRegistrations(RegistrationRepository& registrationRepo,
                                   const StudentRepository& studentRepo,
                                   ClassSectionRepository& sectionRepo,
                                   string& error) const {
    errno = 0;
    ifstream file(registrationFile.c_str());
    if (!file.is_open()) {
        if (errno == ENOENT) {
            return true;
        }
        error = "Khong mo duoc tep " + registrationFile;
        return false;
    }

    string line;
    while (getline(file, line)) {
        if (line.empty() || line.find_first_not_of(" \t\r\n") == string::npos) continue;
        istringstream row(line);
        string id, studentID, sectionID, date;
        if (!(row >> quoted(id) >> quoted(studentID) >>
              quoted(sectionID) >> quoted(date))) {
            error = "Du lieu dang ky khong hop le.";
            return false;
        }
        const Student* student = studentRepo.findById(studentID);
        ClassSection* section = sectionRepo.findById(sectionID);
        if (student == nullptr || section == nullptr ||
            registrationRepo.isRegistered(studentID, sectionID) ||
            !section->tangSoLuong()) {
            error = "Khong the nap dang ky: " + id;
            return false;
        }
        const string regID = id.empty() ? registrationRepo.getRegID(studentID, sectionID) : id;
        if (!registrationRepo.add(Registration(regID, studentID, sectionID, date))) {
            section->giamSoLuong();
            error = "Khong the nap dang ky: " + id;
            return false;
        }
    }
    if (file.bad()) {
        error = "Loi khi doc tep " + registrationFile;
        return false;
    }
    return true;
}

bool FileManager::loadWaitlists(ClassSectionRepository& sectionRepo, string& error) const {
    errno = 0;
    ifstream file(waitlistFile.c_str());
    if (!file.is_open()) {
        if (errno == ENOENT) {
            return true;
        }
        error = "Khong mo duoc tep " + waitlistFile;
        return false;
    }

    string line;
    while (getline(file, line)) {
        if (line.empty() || line.find_first_not_of(" \t\r\n") == string::npos) continue;
        istringstream row(line);
        string maLop, maSV;
        if (!(row >> quoted(maLop) >> quoted(maSV))) continue;
        if (sectionRepo.exists(maLop)) {
            sectionRepo.pushToWaitlist(maLop, maSV);
        }
    }
    if (file.bad()) {
        error = "Loi khi doc tep " + waitlistFile;
        return false;
    }
    return true;
}

bool FileManager::saveWaitlists(const ClassSectionRepository& sectionRepo, string& error) const {
    ofstream file(waitlistFile.c_str());
    if (!file.is_open()) {
        error = "Khong mo duoc tep " + waitlistFile + " de ghi.";
        return false;
    }
    auto cur = sectionRepo.getList().getHead();
    while (cur != nullptr) {
        const string& maLop = cur->data.getMaLopHP();
        const Queue<string>* q = sectionRepo.getWaitlist(maLop);
        if (q != nullptr && !q->empty()) {
            DoubleLinkedList<string> svIDs;
            q->copyTo(svIDs);
            auto sCur = svIDs.getHead();
            while (sCur != nullptr) {
                file << quoted(maLop) << ' ' << quoted(sCur->data) << '\n';
                sCur = sCur->next;
            }
        }
        cur = cur->next;
    }
    return true;
}

bool FileManager::loadAllData(StudentRepository& studentRepo,
                             CourseRepository& courseRepo,
                             CurriculumRepository& curriculumRepo,
                             ClassSectionRepository& sectionRepo,
                             RegistrationRepository& registrationRepo,
                             int& currentSemester,
                             string& error) const {
    return loadSemester(currentSemester, error) &&
           loadStudents(studentRepo, error) &&
           loadCourses(courseRepo, error) &&
           loadCurriculum(curriculumRepo, courseRepo, error) &&
           loadSections(sectionRepo, courseRepo, error) &&
           loadRegistrations(registrationRepo, studentRepo, sectionRepo, error) &&
           loadWaitlists(sectionRepo, error);
}

bool FileManager::saveAllData(const StudentRepository& studentRepo,
                             const CourseRepository& courseRepo,
                             const CurriculumRepository& curriculumRepo,
                             const ClassSectionRepository& sectionRepo,
                             const RegistrationRepository& registrationRepo,
                             int currentSemester,
                             string& error) const {
    if (!ensureDataDir(error)) {
        return false;
    }
    if (!saveSemester(currentSemester, error)) {
        return false;
    }

    ofstream students(studentFile.c_str());
    ofstream courses(courseFile.c_str());
    ofstream curriculum(curriculumFile.c_str());
    ofstream sections(sectionFile.c_str());
    ofstream registrations(registrationFile.c_str());
    if (!students || !courses || !curriculum || !sections || !registrations) {
        error = "Khong mo duoc tep du lieu de ghi.";
        return false;
    }

    auto student = studentRepo.getList().getHead();
    while (student != nullptr) {
        students << quoted(student->data.getMaSV()) << ' '
                 << quoted(student->data.getHoTen()) << ' '
                 << quoted(student->data.getSoDienThoai()) << ' '
                 << quoted(student->data.getEmail()) << ' '
                 << quoted(student->data.getLop()) << ' '
                 << quoted(student->data.getNganhHoc()) << ' '
                 << quoted(student->data.getKhoa()) << ' '
                 << quoted(student->data.getKhoaHoc()) << ' '
                 << student->data.getSoKiDaHoc() << '\n';
        student = student->next;
    }

    auto course = courseRepo.getList().getHead();
    while (course != nullptr) {
        courses << quoted(course->data.getMaMon()) << ' '
                << quoted(course->data.getTenMon()) << ' '
                << course->data.getSoTinChi() << ' '
                << quoted(course->data.getKhoaQuanLy()) << '\n';
        course = course->next;
    }

    auto currItem = curriculumRepo.getList().getHead();
    while (currItem != nullptr) {
        curriculum << quoted(currItem->data.getMaMon()) << ' '
                   << quoted(currItem->data.getKhoa()) << ' '
                   << quoted(currItem->data.getKhoaHoc()) << ' '
                   << quoted(currItem->data.getNganhHoc()) << ' '
                   << currItem->data.getHocKy() << '\n';
        currItem = currItem->next;
    }

    auto section = sectionRepo.getList().getHead();
    while (section != nullptr) {
        sections << quoted(section->data.getMaLopHP()) << ' '
                 << quoted(section->data.getMaMon()) << ' '
                 << quoted(section->data.getGiangVien()) << ' '
                 << quoted(section->data.getThu()) << ' '
                 << section->data.getTietBatDau() << ' '
                 << section->data.getTietKetThuc() << ' '
                 << quoted(section->data.getPhong()) << ' '
                 << section->data.getSiSoToiDa() << ' '
                 << section->data.getHocKy() << ' '
                 << quoted(section->data.getNhomLopHP()) << '\n';
        section = section->next;
    }

    auto registration = registrationRepo.getList().getHead();
    while (registration != nullptr) {
        registrations << quoted(registration->data.getMaDangKy()) << ' '
                      << quoted(registration->data.getMaSV()) << ' '
                      << quoted(registration->data.getMaLopHP()) << ' '
                      << quoted(registration->data.getNgayDangKy()) << '\n';
        registration = registration->next;
    }

    if (!students || !courses || !curriculum || !sections || !registrations) {
        error = "Loi khi ghi tep du lieu.";
        return false;
    }
    return saveWaitlists(sectionRepo, error);
}
