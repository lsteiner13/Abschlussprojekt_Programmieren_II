#include <cmath>
#include <Eigen/Dense>

// MCIGraph normally requires a "tiles" folder at startup. We don't use the
// bundled tile set, so tell it to continue without one.
#define IGNORE_MISSING_TILES_FOLDER
#include "mcigraph.hpp"

int main() {
    // Eigen demo: rotate the point (1, 0) by 45 degrees.
    const double angle = 3.1415 / 4.0;
    Eigen::Matrix2d rotation;
    rotation << std::cos(angle), -std::sin(angle),
                std::sin(angle),  std::cos(angle);
    const Eigen::Vector2d point = rotation * Eigen::Vector2d(1.0, 0.0);

    while (running()) {
        begin_drawing();

        const int cx = get_screen_width() / 2;
        const int cy = get_screen_height() / 2;
        const int radius = 100;

        // Circle in the middle, with a marker on the rotated point.
        draw_circle(cx, cy, radius, true, 0, 0, 0);
        const int px = cx + static_cast<int>(point.x() * radius);
        const int py = cy - static_cast<int>(point.y() * radius);
        draw_line(cx, cy, px, py, 0, 0, 0);
        draw_circle(px, py, 8, false, 255, 0, 0);

        end_drawing();
    }
    return 0;
}
