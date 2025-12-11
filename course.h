//
// Created by ayaba on 08/12/2025.
//

#ifndef COURSE_H
#define COURSE_H
#include "AVL.h"
#include "student.h"
class course {
public:
    int courseId;
    int points;
    int numOfStudents;
    AVLTree<int,student> courseStudents;

    course(int courseId, int points): courseId(courseId), points(points), numOfStudents(0){}

    StatusType enroll_to_course(shared_ptr<student> s){
        if (courseStudents.contains(s->id)){
            return StatusType::FAILURE;
        }
        try{
            courseStudents.insert(s->id, s);
        }
        catch(std::bad_alloc& e) {
            return StatusType::ALLOCATION_ERROR;
        }
        s->numOfCourses++;
        this->numOfStudents++;
        return StatusType::SUCCESS;
    }
};

#endif //COURSE_H
