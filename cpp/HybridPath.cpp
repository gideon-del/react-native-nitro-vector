#include "HybridPath.hpp"
#include "./vector-engine/path/SVGPathParser.h"
namespace margelo::nitro::nitrovector
{
    void HybridPath::moveTo(const Vec2JS &point)
    {
        Path path;
        path.addPoint({{0, 0}, {0, 0}, {point.x, point.y}});

        _compoundPath.addSubPath(path);
    }
    void HybridPath::lineTo(const Vec2JS &point)
    {
        size_t totalPath = _compoundPath.subpathCount();
        if (totalPath == 0)
        {
            Path path;
            path.addPoint({{0, 0}, {0, 0}, {0, 0}});
            path.addPoint({{0, 0}, {0, 0}, {point.x, point.y}});
            _compoundPath.addSubPath(path);
            return;
        }
        Path &lastPath = _compoundPath.subpathAt(totalPath - 1);

        lastPath.addPoint({{0, 0}, {0, 0}, {point.x, point.y}});
    }

    void HybridPath::curveTo(const Vec2JS &cp1, const Vec2JS &cp2, const Vec2JS &cp3)
    {
        if (_compoundPath.subpathCount() == 0)
        {

            Path path;
            path.addPoint({{0, 0}, {0, 0}, {0, 0}});
            _compoundPath.addSubPath(path);
        }

        Path &path = _compoundPath.subpathAt(_compoundPath.subpathCount() - 1);
        PathPoint &lastPoint = path.pointAt(path.pointCount() - 1);

        Vec2 handleOut = Vec2{cp1.x, cp1.y} - lastPoint.position;

        lastPoint.setHandleOut(handleOut);

        Vec2 p3 = Vec2{cp3.x, cp3.y};
        Vec2 handleIn = Vec2{cp2.x, cp2.y} - p3;

        path.addPoint({handleIn, {0, 0}, p3});
    }
    std::string HybridPath::toSvgString()
    {
        return SVGPathParser::toSVGString(_compoundPath);
    }
    void HybridPath::close()
    {
        if (_compoundPath.subpathCount() == 0)
            return;
        Path &path = _compoundPath.subpathAt(_compoundPath.subpathCount() - 1);
        path.close();
    }

    RectJS HybridPath::getBounds()
    {
        Rect bounds = _compoundPath.bounds();

        return RectJS{bounds.width, bounds.height, bounds.x, bounds.y};
    }

    double HybridPath::getLength()
    {
        return _compoundPath.length();
    }

    double HybridPath::getArea()
    {
        return _compoundPath.area();
    }
    double HybridPath::pointCount()
    {
        return _compoundPath.pointCount();
    }
}