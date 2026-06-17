// Local diagnostic tool for inspecting Rive layout metadata outside Unreal.

#include "rive/artboard.hpp"
#include "rive/container_component.hpp"
#include "rive/file.hpp"
#include "rive/layout/layout_component_style.hpp"
#include "rive/layout/layout_enums.hpp"
#include "rive/layout_component.hpp"
#include "rive/text/text_value_run.hpp"
#include "utils/no_op_factory.hpp"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

static std::vector<uint8_t> ReadFile(const char* path)
{
    std::ifstream input(path, std::ios::binary);
    if (!input)
    {
        return {};
    }

    input.seekg(0, std::ios::end);
    const auto size = input.tellg();
    input.seekg(0, std::ios::beg);

    std::vector<uint8_t> bytes(static_cast<size_t>(size));
    input.read(reinterpret_cast<char*>(bytes.data()), size);
    return bytes;
}

static const char* ScaleTypeName(rive::LayoutScaleType type)
{
    switch (type)
    {
        case rive::LayoutScaleType::fixed:
            return "fixed";
        case rive::LayoutScaleType::fill:
            return "fill";
        case rive::LayoutScaleType::hug:
            return "hug";
    }
    return "unknown";
}

static std::string ParentName(rive::Component* component)
{
    auto* parent = component != nullptr ? component->parent() : nullptr;
    if (parent == nullptr)
    {
        return "<none>";
    }
    return parent->name().empty() ? "<unnamed>" : parent->name();
}

static void DumpLayouts(rive::ArtboardInstance* artboard, const char* label)
{
    std::cout << "\n== " << label << " ==\n";
    std::cout << "artboard name=" << artboard->name() << " width="
              << artboard->width() << " height=" << artboard->height()
              << " bounds=(" << artboard->bounds().left() << ", "
              << artboard->bounds().top() << ", " << artboard->bounds().right()
              << ", " << artboard->bounds().bottom() << ") layoutBounds=("
              << artboard->layoutBounds().left() << ", "
              << artboard->layoutBounds().top() << ", "
              << artboard->layoutBounds().right() << ", "
              << artboard->layoutBounds().bottom() << ")\n";

    const auto layoutCount = artboard->count<rive::LayoutComponent>();
    std::cout << "layout component count=" << layoutCount << "\n";
    for (size_t i = 0; i < layoutCount; ++i)
    {
        auto* layout = artboard->objectAt<rive::LayoutComponent>(i);
        if (layout == nullptr)
        {
            continue;
        }

        const auto bounds = layout->layoutBounds();
        auto* style = layout->style();
        const auto widthScale =
            static_cast<rive::LayoutScaleType>(
                style != nullptr ? style->layoutWidthScaleType()
                                 : static_cast<uint32_t>(
                                       rive::LayoutScaleType::fixed));
        const auto heightScale =
            static_cast<rive::LayoutScaleType>(
                style != nullptr ? style->layoutHeightScaleType()
                                 : static_cast<uint32_t>(
                                       rive::LayoutScaleType::fixed));

        std::cout << "layout[" << i << "] name="
                  << (layout->name().empty() ? "<unnamed>" : layout->name())
                  << " parent=" << ParentName(layout)
                  << " widthScale=" << ScaleTypeName(widthScale) << "("
                  << static_cast<int>(widthScale) << ")"
                  << " heightScale=" << ScaleTypeName(heightScale) << "("
                  << static_cast<int>(heightScale) << ")"
                  << " layout=(" << bounds.left() << ", " << bounds.top()
                  << ", " << bounds.width() << " x " << bounds.height()
                  << ")\n";
    }

    const auto textCount = artboard->count<rive::TextValueRun>();
    std::cout << "text run count=" << textCount << "\n";
    for (size_t i = 0; i < textCount; ++i)
    {
        auto* run = artboard->objectAt<rive::TextValueRun>(i);
        if (run == nullptr)
        {
            continue;
        }
        std::cout << "text[" << i << "] name="
                  << (run->name().empty() ? "<unnamed>" : run->name())
                  << " text=\"" << run->text() << "\" parent="
                  << ParentName(run) << "\n";
    }
}

static void AdvanceAndDump(rive::ArtboardInstance* artboard,
                           float width,
                           float height,
                           const char* label)
{
    artboard->width(width);
    artboard->height(height);
    artboard->advance(0.0f);
    DumpLayouts(artboard, label);
}

int main(int argc, const char** argv)
{
    const char* path = argc > 1 ? argv[1]
                                : "Content/RiveSamples/test.riv";
    const auto bytes = ReadFile(path);
    if (bytes.empty())
    {
        std::cerr << "failed to read " << path << "\n";
        return 1;
    }

    rive::NoOpFactory factory;
    rive::ImportResult result = rive::ImportResult::malformed;
    auto file = rive::File::import(bytes, &factory, &result);
    if (file == nullptr || result != rive::ImportResult::success)
    {
        std::cerr << "failed to import " << path << "\n";
        return 1;
    }

    std::cout << "file=" << path << " artboards=" << file->artboardCount()
              << "\n";

    for (size_t i = 0; i < file->artboardCount(); ++i)
    {
        auto artboard = file->artboardAt(i);
        if (artboard == nullptr)
        {
            continue;
        }

        DumpLayouts(artboard.get(), "initial");
        AdvanceAndDump(artboard.get(), artboard->originalWidth(),
                       artboard->originalHeight(), "original size");
        AdvanceAndDump(artboard.get(), 500.0f, 120.0f, "500x120");
        AdvanceAndDump(artboard.get(), 250.0f, 120.0f, "250x120");
    }

    return 0;
}
