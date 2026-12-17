#ifndef SPRING_HPP
#define SPRING_HPP

struct Spring {
    int i, j;   // Indizes der verbundenen Knoten
    double k;   // 1.0 gerade, 1/sqrt(2) diagonal
};

#endif // SPRING_HPP