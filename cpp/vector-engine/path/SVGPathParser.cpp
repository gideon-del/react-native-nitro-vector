#include "SVGPathParser.h"
#include <sstream>
#include <cmath>
#include <algorithm>
CompoundPath SVGPathParser::parse(const std::string &d)
{
    if (d.empty() || d.find_first_not_of(" \t\n\r,") == std::string::npos)
        throw std::runtime_error("SVG path string is empty");
    CompoundPath result;
    Path currentPath;
    Vec2 currentPos{0, 0};
    Vec2 startPos{0, 0};
    Vec2 lastQuadControl{0, 0};
    char lastCmd = 0;
    size_t i = 0;
    while (i < d.length())
    {
        skipWhitespace(d, i);

        if (i >= d.length())
            break;
        char cmd = d[i++];
        bool relative = std::islower(cmd);
        cmd = std::toupper(cmd);
        if (result.subpathCount() == 0 && currentPath.pointCount() == 0 && cmd != 'M')
            throw std::runtime_error(
                "SVG path must begin with 'M' or 'm', got '" +
                std::string(1, d[i - 1]) + "'");
        switch (cmd)
        {
        case 'M':
        {
            if (currentPath.pointCount() > 0)
            {
                result.addSubPath(std::move(currentPath));
                currentPath = Path();
            }

            Vec2 p = readPoint(d, i);
            if (relative)
                p = currentPos + p;
            currentPos = startPos = p;
            currentPath.addPoint({{0, 0}, {0, 0}, p});

            break;
        }
        case 'L':
        {
            while (i < d.length() && isNumberStart(d, i))
            {
                Vec2 p = readPoint(d, i);
                if (relative)
                    p = currentPos + p;
                currentPath.addPoint({{0, 0}, {0, 0}, p});
                currentPos = p;
            }

            break;
        }

        case 'C':
        {

            while (i < d.length() && isNumberStart(d, i))
            {
                Vec2 c1 = readPoint(d, i);
                Vec2 c2 = readPoint(d, i);
                Vec2 p = readPoint(d, i);
                if (relative)
                {
                    c1 = currentPos + c1;
                    c2 = currentPos + c2;
                    p = currentPos + p;
                }
                if (currentPath.pointCount() > 0)
                {
                    auto &prev = currentPath.pointAt(currentPath.pointCount() - 1);
                    prev.handleOut = c1 - prev.position;
                }

                PathPoint newPoint;
                newPoint.position = p;
                newPoint.handleIn = c2 - p;
                currentPath.addPoint(newPoint);

                currentPos = p;
            }

            break;
        }
        case 'Z':
        {
            currentPath.close();
            currentPos = startPos;
            break;
        }
        case 'H':
        {
            while (i < d.length() && isNumberStart(d, i))
            {
                double x = readNumber(d, i);
                Vec2 p = {relative ? currentPos.x + x : x, currentPos.y};
                currentPath.addPoint({{0, 0}, {0, 0}, p});
                currentPos = p;
            }

            break;
        }
        case 'V':
        {
            while (i < d.length() && isNumberStart(d, i))
            {
                double y = readNumber(d, i);
                Vec2 p = {currentPos.x, relative ? currentPos.y + y : y};
                currentPath.addPoint({{0, 0}, {0, 0}, p});
                currentPos = p;
            }

            break;
        }
        case 'S':
        {
            while (i < d.length() && isNumberStart(d, i))
            {
                Vec2 c1 = currentPos;
                if (currentPath.pointCount() > 0)
                {
                    auto prev = currentPath.pointAt(currentPath.pointCount() - 1);
                    c1 = currentPos + (currentPos - prev.absoluteHandleIn());
                }

                Vec2 c2 = readPoint(d, i);
                Vec2 p = readPoint(d, i);

                if (relative)
                {
                    c2 = currentPos + c2;
                    p = currentPos + p;
                }

                if (currentPath.pointCount() > 0)
                {
                    auto &prev = currentPath.pointAt(currentPath.pointCount() - 1);
                    prev.setType(PointType::Symmetric);
                }

                PathPoint newPoint;

                newPoint.position = p;
                newPoint.handleIn = c2 - p;

                currentPath.addPoint(newPoint);
                currentPos = p;
            }
            break;
        }
        case 'Q':
        {
            while (i < d.length() && isNumberStart(d, i))
            {
                Vec2 c = readPoint(d, i);
                Vec2 p = readPoint(d, i);

                if (relative)
                {
                    c = currentPos + c;
                    p = currentPos + p;
                }

                Vec2 c1 = currentPos + (c - currentPos) * (2.0 / 3.0);
                Vec2 c2 = p + (c - p) * (2.0 / 3.0);

                if (currentPath.pointCount() > 0)
                {
                    auto &prev = currentPath.pointAt(currentPath.pointCount() - 1);
                    prev.setHandleOut(c1 - prev.position);
                }

                PathPoint newPoint;
                newPoint.position = p;
                newPoint.setHandleIn(c2 - p);
                currentPath.addPoint(newPoint);
                currentPos = p;
                lastQuadControl = c;
            }
            break;
        }
        case 'T':
        {
            while (i < d.length() && isNumberStart(d, i))
            {
                Vec2 c = (lastCmd == 'Q' || lastCmd == 'T')
                             ? currentPos + (currentPos - lastQuadControl)
                             : currentPos;
                Vec2 p = readPoint(d, i);

                if (relative)
                {

                    p = currentPos + p;
                }

                Vec2 c1 = currentPos + (c - currentPos) * (2.0 / 3.0);
                Vec2 c2 = p + (c - p) * (2.0 / 3.0);

                if (currentPath.pointCount() > 0)
                {
                    auto &prev = currentPath.pointAt(currentPath.pointCount() - 1);
                    prev.setHandleOut(c1 - prev.position);
                }

                PathPoint newPoint;
                newPoint.position = p;
                newPoint.setHandleIn(c2 - p);
                currentPath.addPoint(newPoint);
                currentPos = p;
                lastQuadControl = c;
            }
            break;
        }
        case 'A':
        {
            while (i < d.length() && isNumberStart(d, i))
            {
                double rx = readNumber(d, i);
                double ry = readNumber(d, i);
                double xRot = readNumber(d, i);
                double largeArc = readNumber(d, i);
                double sweep = readNumber(d, i);
                Vec2 p = readPoint(d, i);
                if (relative)
                    p = currentPos + p;

                approximateArc(currentPath, currentPos, p, rx, ry, xRot,
                               (int)largeArc, (int)sweep);
                currentPos = p;
            }
            break;
        }
        default:
            throw std::runtime_error(
                "Unknown SVG command '" + std::string(1, d[i - 1]) + "'");
        }

        lastCmd = cmd;
    }

    if (currentPath.pointCount() > 0)
    {
        result.addSubPath(std::move(currentPath));
    }
    return result;
}
std::string SVGPathParser::toSVGString(const CompoundPath &path)
{
    std::ostringstream ss;
    for (size_t pi = 0; pi < path.subpathCount(); pi++)
    {
        const Path &subpath = path.subpathAt(pi);
        if (subpath.pointCount() == 0)
            continue;

        // MoveTo first point
        const auto &first = subpath.pointAt(0);
        ss << "M " << first.position.x << " " << first.position.y;

        // Segments
        for (size_t i = 0; i < subpath.segmentCount(); i++)
        {
            auto seg = subpath.getSegment(i);

            if (seg.isLine())
            {
                ss << " L " << seg.end().position.x
                   << " " << seg.end().position.y;
            }
            else
            {
                ss << " C " << seg.start().absoluteHandleOut().x
                   << " " << seg.start().absoluteHandleOut().y
                   << " " << seg.end().absoluteHandleIn().x
                   << " " << seg.end().absoluteHandleIn().y
                   << " " << seg.end().position.x
                   << " " << seg.end().position.y;
            }
        }

        if (subpath.isClosed())
            ss << " Z";
    }

    return ss.str();
}
void SVGPathParser::skipWhitespace(const std::string &s, size_t &i)
{
    while (i < s.length() && (std::isspace(s[i]) || s[i] == ','))
        i++;
}

double SVGPathParser::readNumber(const std::string &s, size_t &i)
{
    skipWhitespace(s, i);
    if (i >= s.length())
        throw std::runtime_error("Expected number but reached end of path string");

    if (!std::isdigit(s[i]) && s[i] != '-' && s[i] != '+' && s[i] != '.')
        throw std::runtime_error(
            "Expected number but got '" + std::string(1, s[i]) +
            "' at position " + std::to_string(i));
    size_t start = i;
    if (s[i] == '-' || s[i] == '+')
        i++;
    while (i < s.length() && (std::isdigit(s[i]) || s[i] == '.'))
        i++;

    std::string numStr = s.substr(start, i - start);

    try
    {
        return std::stod(numStr);
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error(
            "Invalid number '" + numStr + "' at position " + std::to_string(start));
    }
}

Vec2 SVGPathParser::readPoint(const std::string &s, size_t &i)
{
    double x = readNumber(s, i);
    double y = readNumber(s, i);

    return {x, y};
}

bool SVGPathParser::isNumberStart(const std::string &s, size_t &i)
{
    skipWhitespace(s, i);

    if (i >= s.length())
        return false;
    return std::isdigit(s[i]) || s[i] == '-' || s[i] == '+' || s[i] == '.';
}

void SVGPathParser::approximateArc(Path &path,
                                   Vec2 p1, Vec2 p2,
                                   double rx, double ry,
                                   double xRotDeg,
                                   int largeArc, int sweep)
{
    if (p1.x == p2.x && p1.y == p2.y)
        return;

    if (rx == 0 || ry == 0)
    {
        path.addPoint({{0, 0}, {0, 0}, p2});
        return;
    }
    const double PI = std::acos(-1.0);
    double rxSqr = rx * rx;
    double rySqr = ry * ry;

    double dx = (p1.x - p2.x) / 2;
    double dy = (p1.y - p2.y) / 2;

    double cosPhi = std::cos(xRotDeg * PI / 180.0);
    double sinPhi = std::sin(xRotDeg * PI / 180.0);
    double xp = cosPhi * dx + sinPhi * dy;
    double yp = -sinPhi * dx + cosPhi * dy;

    double xpSqr = xp * xp;
    double ypSqr = yp * yp;
    // Check if path is inside the ellipse

    double lambda = xpSqr / rxSqr + ypSqr / rySqr;

    if (lambda > 1)
    {
        // Scale the radii
        rx *= std::sqrt(lambda);
        ry *= std::sqrt(lambda);
        rxSqr = rx * rx;
        rySqr = ry * ry;
    }

    // Get distance from actual center of the ellipse
    double numer = (rxSqr * rySqr) - (rxSqr * ypSqr) - (rySqr * xpSqr);
    double denom = (rxSqr * ypSqr) + (rySqr * xpSqr);

    double sq = (numer <= 0 || denom == 0) ? 0 : std::sqrt(numer / denom);

    if (largeArc == sweep)
    {
        sq = -sq;
    }

    // Get center in the rotated frame

    double cxp = sq * rx * yp / ry;
    double cyp = -sq * ry * xp / rx;

    // Undo rotation to get actual center

    double midX = (p1.x + p2.x) / 2;
    double midY = (p1.y + p2.y) / 2;

    double cx = (cosPhi * cxp) - (sinPhi * cyp) + midX;
    double cy = (sinPhi * cxp) + (cosPhi * cyp) + midY;

    // Get start angle and the distance angle
    // This will be used to get the segments to make the perfect
    // arc from cubic bezier curves

    auto angleFrom = [](double ux, double uy, double vx, double vy)
    {
        double dotProd = (ux * vx) + (uy * vy);
        double length = std::sqrt((ux * ux + uy * uy) * (vx * vx + vy * vy));
        double a = std::acos(std::max(-1.0, std::min(1.0, dotProd / length)));
        if (ux * vy - uy * vx < 0)
            a = -a;

        return a;
    };

    double theta1 = angleFrom(1, 0, (xp - cxp) / rx, (yp - cyp) / ry);
    double dTheta = angleFrom((xp - cxp) / rx, (yp - cyp) / ry, (-xp - cxp) / rx, (-yp - cyp) / ry);

    if (!sweep && dTheta > 0)
    {
        dTheta -= 2 * PI;
    }

    if (sweep && dTheta < 0)
    {
        dTheta += 2 * PI;
    }

    int numSeg = (int)std::ceil(std::abs(dTheta) / (PI / 2));
    double dSeg = dTheta / numSeg;

    // Maisonobe constant
    double alpha = std::sin(dSeg) * (std::sqrt(4 + 3 * std::tan(dSeg / 2) * std::tan(dSeg / 2)) - 1) / 3.0;

    double theta = theta1;
    double cosTheta = std::cos(theta);
    double sinTheta = std::sin(theta);

    Vec2 startDeriv = {
        -rx * cosPhi * sinTheta - ry * sinPhi * cosTheta,
        -rx * sinPhi * sinTheta + ry * cosPhi * cosTheta};

    for (int s = 0; s < numSeg; s++)
    {
        double thetaEnd = theta + dSeg;
        double cosEnd = std::cos(thetaEnd);
        double sinEnd = std::sin(thetaEnd);

        Vec2 endPt = {
            cosPhi * rx * cosEnd - sinPhi * ry * sinEnd + cx,
            sinPhi * rx * cosEnd + cosPhi * ry * sinEnd + cy};

        Vec2 endDeriv = {
            -rx * cosPhi * sinEnd - ry * sinPhi * cosEnd,
            -rx * sinPhi * sinEnd + ry * cosPhi * cosEnd};

        Vec2 startPt = {
            cosPhi * rx * cosTheta - sinPhi * ry * sinTheta + cx,
            sinPhi * rx * cosTheta + cosPhi * ry * sinTheta + cy};

        Vec2 c1 = {startPt.x + alpha * startDeriv.x,
                   startPt.y + alpha * startDeriv.y};
        Vec2 c2 = {endPt.x - alpha * endDeriv.x,
                   endPt.y - alpha * endDeriv.y};

        if (path.pointCount() > 0)
        {
            auto &prev = path.pointAt(path.pointCount() - 1);
            prev.setHandleOut(c1 - prev.position);
        }

        PathPoint pt;
        pt.position = endPt;
        pt.setHandleIn(c2 - endPt);
        path.addPoint(pt);

        theta = thetaEnd;
        cosTheta = cosEnd;
        sinTheta = sinEnd;
        startDeriv = endDeriv;
    }
}