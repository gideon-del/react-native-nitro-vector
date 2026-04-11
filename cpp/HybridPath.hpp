#pragma once
#include "../nitrogen/generated/shared/c++/HybridPathSpec.hpp"
#include "./vector-engine/path/CompoundPath.h"
namespace margelo::nitro::nitrovector
{
    class HybridPath : public HybridPathSpec
    {
    public:
        HybridPath() : HybridObject(TAG) {};
        HybridPath(CompoundPath cp) : HybridObject(TAG), _compoundPath(std::move(cp)) {};
        void moveTo(const Vec2JS &point) override;
        void lineTo(const Vec2JS &point) override;
        void curveTo(const Vec2JS &cp1, const Vec2JS &cp2, const Vec2JS &cp3) override;
        RectJS getBounds() override;
        double getLength() override;
        double getArea() override;
        double pointCount() override;
        std::string toSvgString() override;
        void close() override;

    private:
        CompoundPath _compoundPath;
    };
};