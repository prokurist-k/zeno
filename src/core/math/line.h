#ifndef LINE_H
#define LINE_H

#include "point.h"
#include <vector>
namespace Raster
{
std::vector<SPoint> LineHorizontal(SPoint start, SPoint end);
std::vector<SPoint> LineVertical(SPoint start, SPoint end);
std::vector<SPoint> Line(SPoint start, SPoint end);
}

#endif // LINE_H
