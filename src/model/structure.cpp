#include "model/structure.hpp"
#include <cmath>

Structure::Structure(int width, int height){
    // Speichern der Breite und Höhe
    _width = width;
    _height = height;
    // Knoten erzeugen
    for (int row = 0; row < height; ++row) {
        for (int col = 0; col < width; ++col) {
            _nodes.push_back(Node{col, row});
        }
    }

    // Federn erzeugen
    for (int row = 0; row < height; ++row) {
        for (int col = 0; col < width; ++col) {
            int id = nodeId(col, row);
            // horizontale Feder
            if (col < width - 1) {
                _springs.push_back(Spring{id, nodeId(col + 1, row), 1.0});
            }
            // vertikale Feder
            if (row < height - 1) {
                _springs.push_back(Spring{id, nodeId(col, row + 1), 1.0});
            }
            // diagonale Feder rechts unten
            if (col < width - 1 && row < height - 1) {
                _springs.push_back(Spring{id, nodeId(col + 1, row + 1), 1.0 / std::sqrt(2)});
            }
            // diagonale Feder links unten
            if (col > 0 && row < height - 1) {
                _springs.push_back(Spring{id, nodeId(col - 1, row + 1), 1.0 / std::sqrt(2)});
            }
        }
    }
}

int Structure::nodeId(int col, int row) const {
    return row * _width + col;
}

//rückgabe als pointer, wegen großen datenmengen, die sonst kopiert werden müssten
Node& Structure::node(int id) {
    return _nodes[id];
}

const std::vector<Node>& Structure::nodes() const {
    return _nodes;
}

const std::vector<Spring>& Structure::springs() const {
    return _springs;
}

int Structure::activeNodeCount() const {
    int count = 0;
    for (Node node : _nodes) {
        if (node.active) {
            count++;
        }
    }
    return count;
}