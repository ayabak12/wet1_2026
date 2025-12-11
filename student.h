//
// Created by ayaba on 08/12/2025.
//

#ifndef STUDENT_H
#define STUDENT_H
class student {
public:
    int id;
    int points;
    int numOfCourses;

    student(int id, int points) : id(id), points(points), numOfCourses(0){}

    void addPoints(int added) {
        points += added;
    }

};
#endif //STUDENT_H
