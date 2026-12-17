#ifndef NODE_HPP
#define NODE_HPP

struct Node {
    int col, row;               // Position im Gitter
    bool active = true;         // false = wegoptimiert
    bool fixedX = false;        // Lager in x
    bool fixedZ = false;        // Lager in z
    double fx = 0.0, fz = 0.0;  // äußere Kraft
};

#endif // NODE_HPP