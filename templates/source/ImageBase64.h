// SPDX-License-Identifier: GPL-3.0-or-later
// ixi audio template (from SonicPen) — images inside JSON sessions as base64 PNG, so a session file is
// self-contained (no side files to lose). Copy into plugin/Source/ and change the namespace.
//
//   obj->setProperty ("drawing", ixi::imageToBase64 (drawing));
//   auto img = ixi::imageFromBase64 (data["drawing"].toString(), { 640, 640 });
//
// A 640x640 drawing is typically 20-200 KB of base64. Keep it out of loops that index juce::String
// character by character (UTF-8: O(n^2), see guide §10).
#pragma once

#include <juce_graphics/juce_graphics.h>

namespace ixi
{

inline juce::String imageToBase64 (const juce::Image& img)
{
    if (! img.isValid()) return {};
    juce::MemoryOutputStream mo;
    juce::PNGImageFormat().writeImageToStream (img, mo);
    return juce::Base64::toBase64 (mo.getData(), mo.getDataSize());
}

// Returns an invalid Image for empty or broken data. With a size, the result is ARGB and rescaled to it
// (a session written by another version or edited by hand can carry any size).
inline juce::Image imageFromBase64 (const juce::String& s, juce::Rectangle<int> size = {})
{
    if (s.isEmpty()) return {};
    juce::MemoryOutputStream mo;
    if (! juce::Base64::convertFromBase64 (mo, s)) return {};
    auto img = juce::ImageFileFormat::loadFrom (mo.getData(), mo.getDataSize());
    if (! img.isValid()) return {};
    img = img.convertedToFormat (juce::Image::ARGB);
    if (! size.isEmpty() && img.getBounds() != size.withZeroOrigin())
        img = img.rescaled (size.getWidth(), size.getHeight(), juce::Graphics::highResamplingQuality);
    return img;
}

} // namespace ixi
