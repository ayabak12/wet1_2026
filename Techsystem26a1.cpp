// You can edit anything you want in this file.
// However you need to implement all public StudentCourseManager function, as provided below as a template

#include "TechSystem26a1.h"


TechSystem::TechSystem()
{

}

TechSystem::~TechSystem()
{

}

StatusType TechSystem::addStudent(int studentId)
{
    if(studentId <= 0) {
        return StatusType::INVALID_INPUT;
    }
    shared_ptr<student> s = m_students.getValuePtr(studentId);
    if (s != nullptr){
        return StatusType::FAILURE;
    }
    try{
        m_students.insert(studentId, make_shared<student>(studentId, -toAdd));
    }
    catch (bad_alloc& e){
        return StatusType::ALLOCATION_ERROR;
    }
    return StatusType::SUCCESS;
}

StatusType TechSystem::removeStudent(int studentId)
{
    if (studentId <= 0){
        return StatusType::INVALID_INPUT;
    }
    shared_ptr<student> s = m_students.getValuePtr(studentId);
    if (s == nullptr){
        return StatusType::FAILURE;
    }
    int counter = s->numOfCourses;
    if (counter == 0){
        m_students.remove(studentId);
        return StatusType::SUCCESS;
    }
    return StatusType::FAILURE;
}

StatusType TechSystem::addCourse(int courseId, int points)
{
    if (courseId <= 0 || points <= 0){
        return StatusType::INVALID_INPUT;
    }
    shared_ptr<course> c = m_courses.getValuePtr(courseId);
    if (c != nullptr){
        return StatusType::FAILURE;
    }
    else{
        m_courses.insert(courseId, make_shared<course>(courseId, points));
        return StatusType::SUCCESS;
    }
}

StatusType TechSystem::removeCourse(int courseId)
{
    if(courseId <= 0) {
        return StatusType::INVALID_INPUT;
    }
    shared_ptr<course> c = m_courses.getValuePtr(courseId);
    if (c == nullptr){
        return StatusType::FAILURE;
    }
    if (c->numOfStudents != 0){
        return StatusType::FAILURE;
    }
    m_courses.remove(courseId);
    return StatusType::SUCCESS;
}

StatusType TechSystem::enrollStudent(int studentId, int courseId)
{
    if (studentId <= 0 || courseId <= 0){
        return StatusType::INVALID_INPUT;
    }
    shared_ptr<course> course = m_courses.getValuePtr(courseId);
    if (course == nullptr){
        return StatusType::FAILURE;
    }
    shared_ptr<student> s = m_students.getValuePtr(studentId);
    if (s == nullptr){
        return StatusType::FAILURE;
    }
    return course->enroll_to_course(s);
}

StatusType TechSystem::completeCourse(int studentId, int courseId)
{
    if (courseId <= 0 || studentId <= 0){
        return StatusType::INVALID_INPUT;
    }
    shared_ptr<course> c = m_courses.getValuePtr(courseId);
    if (c == nullptr){
        return StatusType::FAILURE;
    }
    shared_ptr<student> s = c->courseStudents.getValuePtr(studentId);
    if (s == nullptr){
        return StatusType::FAILURE;
    }
    c->courseStudents.remove(studentId);
    c->numOfStudents--;
    s->numOfCourses--;
    s->addPoints(c->points);
    return StatusType::SUCCESS;
}


StatusType TechSystem::awardAcademicPoints(int points)
{
    if(points <= 0) {
        return StatusType::INVALID_INPUT;
    }
    toAdd += points;
    return StatusType::SUCCESS;
}

output_t<int> TechSystem::getStudentPoints(int studentId)
{
    if(studentId <= 0) {
        return StatusType::INVALID_INPUT;
    }
    shared_ptr<student> s = m_students.getValuePtr(studentId);
    if(s == nullptr) {
        return StatusType::FAILURE;
    }
    return s->points + toAdd;
}