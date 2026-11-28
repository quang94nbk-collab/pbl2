#include <iostream>
#include <cassert>
#include "manager/system.h"

using namespace std;

void testSystemManagerFlow() {
    cout << "=== RUNNING INTEGRATION TEST FOR MERGED ARCHITECTURE ===" << endl;
    SystemManager sm;
    sm.setCurrentSemester(1);

    // 1. Add Students: Student(maSV, ten, sdt, mail, lop, nganh, khoa, khoaHoc)
    Student s1("SV01", "Nguyen Van A", "0123456789", "a@test.com", "21TCLC_DT1", "CNTT", "CNTT", "K21");
    Student s2("SV02", "Tran Thi B",   "0987654321", "b@test.com", "21TCLC_DT1", "CNTT", "CNTT", "K21");
    assert(sm.addStudent(s1));
    assert(sm.addStudent(s2));
    assert(sm.findStudent("SV01") != nullptr);
    assert(sm.findStudent("SV02") != nullptr);
    cout << "[PASS] Add Students" << endl;

    // 2. Add Course: Course(ma, ten, tinChi, khoaQL) + CurriculumCourse
    Course c1("CS101", "Lap trinh C++", 3, "CNTT");
    assert(sm.addCourse(c1));
    assert(sm.findCourse("CS101") != nullptr);
    assert(sm.addCurriculumCourse(CurriculumCourse("CS101", "CNTT", "K21", "CNTT", 1)));
    cout << "[PASS] Add Course & CurriculumCourse" << endl;

    // 3. Add ClassSection with capacity = 1
    // ClassSection(maLop, maMonHoc, gv, ngayHoc, start, end, phong, maxSV, hk, group)
    ClassSection sec1("HP01", "CS101", "Thay An", "Hai", 1, 3, "A101", 1, 1);
    assert(sm.addClassSection(sec1));
    ClassSection* foundSec = sm.findClassSection("HP01");
    assert(foundSec != nullptr);
    // Verify OOP link: Section has MonHoc pointer
    assert(foundSec->getMonHoc() != nullptr);
    assert(foundSec->getMonHoc()->getMaMon() == "CS101");
    // Verify OOP link: Course has Section pointer
    Course* foundCourse = sm.findCourse("CS101");
    assert(!foundCourse->getDanhSachLopHP().empty());
    assert(foundCourse->getDanhSachLopHP().getHead()->data->getMaLopHP() == "HP01");
    cout << "[PASS] Add ClassSection & OOP Object Linking (Course <-> Section)" << endl;

    // 4. Test Course deletion restriction (cannot delete course if section exists)
    string errReason;
    assert(!sm.deleteCourse("CS101", &errReason));
    cout << "[PASS] Course deletion prevented when class section exists: " << errReason << endl;

    // 5. Register SV01 to HP01 (succeeds)
    assert(sm.registerClass("SV01", "HP01", "2026-11-24"));
    assert(sm.isSectionRegistered("SV01", "HP01"));
    assert(foundSec->getSoLuongDaDangKy() == 1);
    assert(!foundSec->conCho());
    cout << "[PASS] Register SV01 to HP01 (Class is now full)" << endl;

    // 6. Register SV02 to HP01 (Class is full -> Waitlist exception)
    bool threwFull = false;
    try {
        sm.registerClass("SV02", "HP01", "2026-11-24");
    } catch (const ClassFullException& e) {
        threwFull = true;
    }
    assert(threwFull);
    assert(sm.isStudentInWaitlist("SV02", "HP01"));
    assert(sm.hasWaitlist("HP01"));
    assert(sm.getWaitlistCount("HP01") == 1);
    cout << "[PASS] SV02 automatically placed into Waitlist" << endl;

    // 7. Cancel SV01 -> SV02 automatically promoted from waitlist!
    DoubleLinkedList<string> notices;
    assert(sm.cancelRegistration("SV01", "HP01", &notices));
    assert(!sm.isSectionRegistered("SV01", "HP01"));
    assert(sm.isSectionRegistered("SV02", "HP01")); // SV02 auto-promoted!
    assert(!sm.hasWaitlist("HP01")); // Waitlist is now empty
    cout << "[PASS] SV01 canceled, SV02 auto-promoted from waitlist" << endl;

    // 8. Delete Section cascades registrations & waitlists
    assert(sm.deleteClassSection("HP01"));
    assert(sm.findClassSection("HP01") == nullptr);
    assert(!sm.isSectionRegistered("SV02", "HP01"));
    assert(foundCourse->getDanhSachLopHP().empty());
    cout << "[PASS] ClassSection deleted & cascaded registrations/waitlists" << endl;

    // 9. Course can now be safely deleted
    assert(sm.deleteCourse("CS101"));
    assert(sm.findCourse("CS101") == nullptr);
    cout << "[PASS] Course safely deleted when no sections remain" << endl;

    // 10. Multi-curriculum course test (Giai tich 1: NganhA HK1, NganhB HK2)
    Student sA("SV_A", "Nguyen A", "0900000001", "a@dut.vn", "25A", "NganhA", "KhoaA", "K25");
    Student sB("SV_B", "Tran B",   "0900000002", "b@dut.vn", "25B", "NganhB", "KhoaB", "K25");
    Student sC("SV_C", "Le C",     "0900000003", "c@dut.vn", "25C", "NganhC", "KhoaC", "K25");
    assert(sm.addStudent(sA) && sm.addStudent(sB) && sm.addStudent(sC));
    assert(sm.addCourse(Course("3190111", "Giai tich 1", 4, "Khoa Toan")));
    assert(sm.addCurriculumCourse(CurriculumCourse("3190111", "KhoaA", "K25", "NganhA", 1)));
    assert(sm.addCurriculumCourse(CurriculumCourse("3190111", "KhoaB", "K25", "NganhB", 2)));

    assert(sm.addClassSection(ClassSection("GT1_HK1", "3190111", "GV1", "2", 1, 3, "B101", 10, 1)));
    assert(sm.addClassSection(ClassSection("GT1_HK2", "3190111", "GV2", "3", 1, 3, "B102", 10, 2)));

    sm.setCurrentSemester(1);
    assert(sm.registerClass("SV_A", "GT1_HK1", "2026-11-28"));
    bool blockedB_HK1 = false;
    try { sm.registerClass("SV_B", "GT1_HK1", "2026-11-28"); }
    catch (const WrongSemesterException&) { blockedB_HK1 = true; }
    assert(blockedB_HK1);

    bool blockedC = false;
    try { sm.registerClass("SV_C", "GT1_HK1", "2026-11-28"); }
    catch (const NotEligibleException&) { blockedC = true; }
    assert(blockedC);

    sm.setCurrentSemester(2);
    assert(sm.registerClass("SV_B", "GT1_HK2", "2026-11-28"));
    bool blockedA_HK2 = false;
    try { sm.registerClass("SV_A", "GT1_HK2", "2026-11-28"); }
    catch (const WrongSemesterException&) { blockedA_HK2 = true; }
    assert(blockedA_HK2);
    cout << "[PASS] Multi-curriculum Giai tich 1 (NganhA HK1, NganhB HK2)" << endl;

    assert(sm.deleteClassSection("GT1_HK1") && sm.deleteClassSection("GT1_HK2"));
    assert(sm.deleteCourse("3190111"));
    assert(sm.deleteStudent("SV_A") && sm.deleteStudent("SV_B") && sm.deleteStudent("SV_C"));

    // 11. Delete student
    assert(sm.deleteStudent("SV01"));
    assert(sm.deleteStudent("SV02"));
    assert(sm.findStudent("SV01") == nullptr);
    assert(sm.findStudent("SV02") == nullptr);
    cout << "[PASS] Students deleted cleanly" << endl;

    cout << "\n>>> ALL REPOSITORY & BUSINESS LOGIC TESTS PASSED PERFECTLY! <<<" << endl;
}

int main() {
    testSystemManagerFlow();
    return 0;
}
