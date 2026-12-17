#include <cmath>
#include <Eigen/Dense>
#include "model/structure.hpp"

// MCIGraph normally requires a "tiles" folder at startup. We don't use the
// bundled tile set, so tell it to continue without one.
#define IGNORE_MISSING_TILES_FOLDER
#include "mcigraph.hpp"

int main() {

    /*Test the Structure class (width, height)
    //----------
    //----------
    //----------
    //unten links loslager
    //unten rechts festlager
    
    *  (0,0) ----------> +X (rechts)
    *    |
    *    |
    *    |
    *    |
    *    v
    *   +Z (unten)
    */

    //width = 10, height = 3
    // Gitter für Structure(10, 3):  width = 10 (Spalten), height = 3 (Zeilen)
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
    //
    // zahlen = Knoten-ID = row * width + col
    // keine diagonale federn, schwer zum zeichnen
    Structure testStructure(11, 3);
    const int posLoslager = testStructure.nodeId(0, 2);
    const int posFestlager = testStructure.nodeId(10, 2);
    const int posKraft = testStructure.nodeId(5, 0);

    //assign lager to structure
    std::cout << "Loslager position: " << posLoslager << std::endl;
    std::cout << "Festlager position: " << posFestlager << std::endl;
    std::cout << "Kraft position: " << posKraft << std::endl;
    std::cout << "Anzahl Federn" << testStructure.springs().size() << std::endl;
    std::cout << "Anzahl Knoten" << testStructure.nodes().size() << std::endl;

    //loslager: x frei, z fest
    testStructure.node(posLoslager).fixedX = false;
    testStructure.node(posLoslager).fixedZ = true;
    //festlager: x fest, z fest
    testStructure.node(posFestlager).fixedX = true;
    testStructure.node(posFestlager).fixedZ = true;

    //assign kraft to structure
    testStructure.node(posKraft).fz = 100.0;


    //todo next 
    //try solving for first spring, then with multiple springs, then with structure




    return 0;
}
