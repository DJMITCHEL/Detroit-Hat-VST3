#pragma once

#include <JuceHeader.h>

class DetroitLookAndFeel : public juce::LookAndFeel_V4
{
public:
    DetroitLookAndFeel();
    ~DetroitLookAndFeel() override = default;

    // Colors
    static constexpr juce::Colour backgroundDark = juce::Colour(0xFF181818);
    static constexpr juce::Colour backgroundMedium = juce::Colour(0xFF202020);
    static constexpr juce::Colour backgroundLight = juce::Colour(0xFF2A2A2A);
    static constexpr juce::Colour accentYellow = juce::Colour(0xFFFFC400);
    static constexpr juce::Colour accentYellowDim = juce::Colour(0xFFCC9D00);
    static constexpr juce::Colour textPrimary = juce::Colour(0xFFFFFFFF);
    static constexpr juce::Colour textSecondary = juce::Colour(0xFFB0B0B0);
    static constexpr juce::Colour textMuted = juce::Colour(0xFF666666);
    static constexpr juce::Colour borderColor = juce::Colour(0xFF333333);
    static constexpr juce::Colour highlightColor = juce::Colour(0xFF444444);

    // Knob colors
    static constexpr juce::Colour knobTrack = juce::Colour(0xFF2D2D2D);
    static constexpr juce::Colour knobThumb = accentYellow;
    static constexpr juce::Colour knobOutline = juce::Colour(0xFF3D3D3D);

    // Initialize all colors
    void initializeColors();

    // Fonts
    juce::Font getDefaultFont(float height = 13.0f) const;
    juce::Font getBoldFont(float height = 13.0f) const;
    juce::Font getMonoFont(float height = 12.0f) const;

    // Custom drawing
    void drawRotarySlider(juce::Graphics&, int x, int y, int width, int height,
                          float sliderPos, float rotaryStartAngle, float rotaryEndAngle,
                          juce::Slider&) override;

    void drawLinearSlider(juce::Graphics&, int x, int y, int width, int height,
                          float sliderPos, float minSliderPos, float maxSliderPos,
                          juce::Slider::SliderStyle, juce::Slider&) override;

    void drawComboBox(juce::Graphics&, int width, int height, bool isButtonDown,
                      int buttonX, int buttonY, int buttonW, int buttonH,
                      juce::ComboBox&) override;

    void drawPopupMenuItem(juce::Graphics&, const juce::Rectangle<int>&,
                           bool isSeparator, bool isActive, bool isHighlighted,
                           bool isTicked, bool hasSubMenu, const juce::String& text,
                           const juce::String& shortcutKey, const juce::Drawable* icon,
                           const juce::Colour* textColour) override;

    void drawButtonBackground(juce::Graphics&, juce::Button&,
                              const juce::Colour& backgroundColour,
                              bool shouldDrawButtonAsHighlighted,
                              bool shouldDrawButtonAsDown) override;

    void drawToggleButton(juce::Graphics&, juce::ToggleButton&,
                          bool shouldDrawButtonAsHighlighted,
                          bool shouldDrawButtonAsDown) override;

    void drawLabel(juce::Graphics&, juce::Label&) override;

    int getPopupMenuBorderSize() override { return 1; }

    juce::Font getPopupMenuFont() override { return getDefaultFont(12.0f); }

    // Tab bar
    void drawTabButton(juce::Graphics&, juce::TabBarButton&,
                       bool isMouseOver, bool isMouseDown) override;

    int getTabButtonSpaceAroundImage() override { return 8; }
    int getTabButtonOverlap(int tabDepth) override { return 0; }

    // Scrollbar
    void drawScrollbar(juce::Graphics&, juce::ScrollBar&,
                       int x, int y, int width, int height,
                       bool isScrollbarVertical, int thumbStartPosition,
                       int thumbSize, bool isMouseOver, bool isMouseDown) override;

    // Tooltip
    void drawTooltip(juce::Graphics&, const juce::String&, int width, int height) override;

private:
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DetroitLookAndFeel)
};