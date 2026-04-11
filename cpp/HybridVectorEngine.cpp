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

        try
        {
            return std::make_shared<HybridPath>(SVGPathParser::parse(d));
        }
        catch (const std::exception &e)
        {
            throw std::runtime_error(std::string("SVG parse error: ") + e.what());
        }
    }
}