#include "HybridVectorEngine.hpp"
#include "HybridPath.hpp"
#include "./vector-engine/path/SVGPathParser.h"
namespace margelo::nitro::nitrovector
{
    std::shared_ptr<HybridPathSpec> HybridVectorEngine::createPath()
    {
        return std::make_shared<HybridPath>();
    }
    std::shared_ptr<HybridPathSpec> HybridVectorEngine::parseSvgPath(const std::string &d)
    {
        if (d.empty())
        {
            return std::make_shared<HybridPath>();
        }

        try
        {
            return std::make_shared<HybridPath>(SVGPathParser::parse(d));
        }
        catch (const std::exception &e)
        {
            return std::make_shared<HybridPath>();
        }
    }
}