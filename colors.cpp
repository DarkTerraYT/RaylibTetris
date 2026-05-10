#include <colors.h>

const Color lightGray = {120, 120, 127, 255};
const Color gray = {78, 85, 92, 255};
const Color darkGray = {26, 31, 40, 255};
const Color green = {47, 230, 23, 255};
const Color red = {232, 18, 18, 255};
const Color orange = {226, 116, 18, 255};
const Color yellow = {237, 235, 4, 255};
const Color purple = {166, 0, 247, 255};
const Color cyan = {21, 204, 209, 255};
const Color blue = {13, 63, 216, 255};

std::vector<Color> GetCellColors()
{
    return {darkGray, green, red, orange, yellow, purple, cyan, blue};
}