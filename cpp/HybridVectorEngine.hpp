#pragma once
#include "../nitrogen/generated/shared/c++/HybridVectorEngineSpec.hpp"

namespace margelo::nitro::nitrovector
{
    class HybridVectorEngine : public HybridVectorEngineSpec
    {
    public:
        HybridVectorEngine() : HybridObject(TAG) {};
        std::shared_ptr<HybridPathSpec> createPath() override;
        std::shared_ptr<HybridPathSpec> parseSvgPath(const std::string &d) override;
    };
}