#ifndef STRUCTURE_HPP
#define STRUCTURE_HPP

#include <vector>
#include "model/Node.hpp"
#include "model/Spring.hpp"

class Structure {
public:
    // Gitter für Structure
    //
    //         col:  0    1    2    3    4    5    6    7    8    9
    //               <------------------- width ------------------->     x
    //             +------------------------------------------------->
    //   row 0   ^ |  0 -- 1 -- 2 -- 3 -- 4 -- 5 -- 6 -- 7 -- 8 -- 9
    //           | |  |    |    |    |    |    |    |    |    |    |
    //   row 1 height 10 - 11 - 12 - 13 - 14 - 15 - 16 - 17 - 18 - 19
    //           | |  |    |    |    |    |    |    |    |    |    |
    //   row 2   v | 20 - 21 - 22 - 23 - 24 - 25 - 26 - 27 - 28 - 29
    //             v
    //             z
    Structure(int width, int height);
    int nodeId(int col, int row) const;
    Node& node(int id);
    const std::vector<Node>& nodes() const;
    const std::vector<Spring>& springs() const;
    int activeNodeCount() const;        // = Masse, weil m = 1 kg

private:
    int _width, _height;
    std::vector<Node> _nodes;
    std::vector<Spring> _springs;
};

#endif // STRUCTURE_HPP