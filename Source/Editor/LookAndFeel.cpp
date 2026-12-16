#include "LookAndFeel.h"

DetroitLookAndFeel::DetroitLookAndFeel()
{
    initializeColors();

    setDefaultSansSerifTypeface(juce::Font("Segoe UI", 13.0f, juce::Font::plain));
    setDefaultSerifTypeface(juce::Font("Segoe UI", 13.0f, juce::Font::plain));
    setDefaultMonospaceTypeface(juce::Font("Consolas", 12.0f, juce::Font::plain));
}

void DetroitLookAndFeel::initializeColors()
{
    // Main colors
    setColour(juce::ResizableWindow::backgroundColourId, backgroundDark);
    setColour(juce::DocumentWindow::backgroundColourId, backgroundDark);
    setColour(juce::PanelWindow::backgroundColourId, backgroundMedium);

    // Text
    setColour(juce::Label::textColourId, textPrimary);
    setColour(juce::Label::outlineColourId, borderColor);
    setColour(juce::TextEditor::textColourId, textPrimary);
    setColour(juce::TextEditor::backgroundColourId, backgroundLight);
    setColour(juce::TextEditor::outlineColourId, borderColor);
    setColour(juce::TextEditor::highlightColourId, accentYellow.withAlpha(0.3f));
    setColour(juce::TextEditor::highlightedTextColourId, textPrimary);

    // Buttons
    setColour(juce::TextButton::buttonColourId, backgroundMedium);
    setColour(juce::TextButton::buttonOnColourId, accentYellow);
    setColour(juce::TextButton::textColourOnId, backgroundDark);
    setColour(juce::TextButton::textColourOffId, textPrimary);
    setColour(juce::ToggleButton::textColourId, textPrimary);
    setColour(juce::ToggleButton::tickColourId, accentYellow);
    setColour(juce::ToggleButton::tickDisabledColourId, textMuted);

    // Sliders
    setColour(juce::Slider::thumbColourId, knobThumb);
    setColour(juce::Slider::trackColourId, knobTrack);
    setColour(juce::Slider::backgroundColourId, backgroundMedium);
    setColour(juce::Slider::rotarySliderFillColourId, accentYellow);
    setColour(juce::Slider::rotarySliderOutlineColourId, knobOutline);
    setColour(juce::Slider::textBoxTextColourId, textPrimary);
    setColour(juce::Slider::textBoxBackgroundColourId, backgroundLight);
    setColour(juce::Slider::textBoxOutlineColourId, borderColor);

    // ComboBox
    setColour(juce::ComboBox::backgroundColourId, backgroundLight);
    setColour(juce::ComboBox::textColourId, textPrimary);
    setColour(juce::ComboBox::outlineColourId, borderColor);
    setColour(juce::ComboBox::arrowColourId, accentYellow);
    setColour(juce::PopupMenu::backgroundColourId, backgroundMedium);
    setColour(juce::PopupMenu::textColourId, textPrimary);
    setColour(juce::PopupMenu::highlightedBackgroundColourId, highlightColor);
    setColour(juce::PopupMenu::highlightedTextColourId, accentYellow);
    setColour(juce::PopupMenu::borderColourId, borderColor);

    // TabbedComponent
    setColour(juce::TabbedComponent::backgroundColourId, backgroundDark);
    setColour(juce::TabbedComponent::tabOutlineColourId, borderColor);
    setColour(juce::TabbedComponent::frontOutlineColourId, accentYellow);
    setColour(juce::TabbedComponent::frontTextColourId, accentYellow);
    setColour(juce::TabbedComponent::backTextColourId, textSecondary);
    setColour(juce::TabbedComponent::activeTabBackgroundColourId, backgroundMedium);
    setColour(juce::TabbedComponent::inactiveTabBackgroundColourId, backgroundDark);

    // TreeView / ListBox
    setColour(juce::TreeView::backgroundColourId, backgroundDark);
    setColour(juce::TreeView::linesColourId, borderColor);
    setColour(juce::ListBox::backgroundColourId, backgroundDark);
    setColour(juce::ListBox::outlineColourId, borderColor);
    setColour(juce::ListBox::textColourId, textPrimary);
    setColour(juce::ListBox::highlightColourId, accentYellow.withAlpha(0.3f));
    setColour(juce::ListBox::highlightedTextColourId, textPrimary);

    // Scrollbar
    setColour(juce::ScrollBar::backgroundColourId, backgroundDark);
    setColour(juce::ScrollBar::thumbColourId, accentYellowDim);
    setColour(juce::ScrollBar::trackColourId, backgroundDark);
    setColour(juce::ScrollBar::buttonColourId, backgroundMedium);

    // Tooltip
    setColour(juce::TooltipWindow::backgroundColourId, backgroundMedium);
    setColour(juce::TooltipWindow::textColourId, textPrimary);
    setColour(juce::TooltipWindow::outlineColourId, accentYellow);
}

juce::Font DetroitLookAndFeel::getDefaultFont(float height) const
{
    return juce::Font("Segoe UI", height, juce::Font::plain);
}

juce::Font DetroitLookAndFeel::getBoldFont(float height) const
{
    return juce::Font("Segoe UI", height, juce::Font::bold);
}

juce::Font DetroitLookAndFeel::getMonoFont(float height) const
{
    return juce::Font("Consolas", height, juce::Font::plain);
}

void DetroitLookAndFeel::drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                                          float sliderPos, float rotaryStartAngle, float rotaryEndAngle,
                                          juce::Slider& slider)
{
    auto bounds = juce::Rectangle<int>(x, y, width, height).toFloat().reduced(4.0f);
    auto radius = juce::jmin(bounds.getWidth(), bounds.getHeight()) / 2.0f;
    auto centre = bounds.getCentre();

    // Background track
    juce::Path trackPath;
    trackPath.addCentredArc(centre.x, centre.y, radius, radius, 0.0f,
                            rotaryStartAngle, rotaryEndAngle, true);
    g.setColour(knobTrack);
    g.strokePath(trackPath, juce::PathStrokeType(4.0f));

    // Value arc
    if (slider.isEnabled())
    {
        float angle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);
        juce::Path valuePath;
        valuePath.addCentredArc(centre.x, centre.y, radius, radius, 0.0f,
                                rotaryStartAngle, angle, true);
        g.setColour(accentYellow);
        g.strokePath(valuePath, juce::PathStrokeType(4.0f));
    }

    // Center dot
    g.setColour(backgroundDark);
    g.fillEllipse(centre.x - 6, centre.y - 6, 12, 12);

    // Indicator line
    float angle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);
    juce::Point<float> p1(centre.x + std::cos(angle) * (radius - 8),
                          centre.y + std::sin(angle) * (radius - 8));
    juce::Point<float> p2(centre.x + std::cos(angle) * (radius - 16),
                          centre.y + std::sin(angle) * (radius - 16));
    g.setColour(accentYellow);
    g.drawLine(p1, p2, 2.0f);

    // Text box
    if (slider.getTextBoxPosition() != juce::Slider::NoTextBox)
    {
        juce::LookAndFeel_V4::drawRotarySlider(g, x, y, width, height,
                                               sliderPos, rotaryStartAngle, rotaryEndAngle, slider);
    }
}

void DetroitLookAndFeel::drawLinearSlider(juce::Graphics& g, int x, int y, int width, int height,
                                          float sliderPos, float minSliderPos, float maxSliderPos,
                                          juce::Slider::SliderStyle style, juce::Slider& slider)
{
    auto bounds = juce::Rectangle<float>(x, y, width, height);

    if (style == juce::Slider::LinearHorizontal || style == juce::Slider::LinearVertical)
    {
        bool isHorizontal = (style == juce::Slider::LinearHorizontal);
        float trackWidth = isHorizontal ? 4.0f : 4.0f;
        float trackHeight = isHorizontal ? bounds.getHeight() : bounds.getWidth();

        // Track
        juce::Rectangle<float> track;
        if (isHorizontal)
            track = juce::Rectangle<float>(bounds.getX(), bounds.getCentreY() - trackWidth / 2,
                                           bounds.getWidth(), trackWidth);
        else
            track = juce::Rectangle<float>(bounds.getCentreX() - trackWidth / 2, bounds.getY(),
                                           trackWidth, bounds.getHeight());

        g.setColour(knobTrack);
        g.fillRect(track);

        // Filled portion
        juce::Rectangle<float> fill = track;
        if (isHorizontal)
            fill.setWidth(sliderPos - bounds.getX());
        else
        {
            fill.setY(sliderPos);
            fill.setHeight(bounds.getBottom() - sliderPos);
        }

        g.setColour(accentYellow);
        g.fillRect(fill);

        // Thumb
        float thumbSize = isHorizontal ? 16.0f : 16.0f;
        juce::Rectangle<float> thumb;
        if (isHorizontal)
            thumb = juce::Rectangle<float>(sliderPos - thumbSize / 2, bounds.getCentreY() - thumbSize / 2,
                                           thumbSize, thumbSize);
        else
            thumb = juce::Rectangle<float>(bounds.getCentreX() - thumbSize / 2, sliderPos - thumbSize / 2,
                                           thumbSize, thumbSize);

        g.setColour(accentYellow);
        g.fillEllipse(thumb);
        g.setColour(knobOutline);
        g.drawEllipse(thumb, 1.0f);
    }
    else
    {
        juce::LookAndFeel_V4::drawLinearSlider(g, x, y, width, height,
                                               sliderPos, minSliderPos, maxSliderPos, style, slider);
    }
}

void DetroitLookAndFeel::drawComboBox(juce::Graphics& g, int width, int height, bool isButtonDown,
                                      int buttonX, int buttonY, int buttonW, int buttonH,
                                      juce::ComboBox& box)
{
    juce::Rectangle<float> bounds(0, 0, width, height);
    g.setColour(backgroundLight);
    g.fillRoundedRectangle(bounds, 4.0f);
    g.setColour(borderColor);
    g.drawRoundedRectangle(bounds, 4.0f, 1.0f);

    // Arrow
    juce::Path arrow;
    float arrowX = buttonX + buttonW / 2.0f;
    float arrowY = buttonY + buttonH / 2.0f;
    arrow.addTriangle(arrowX - 4, arrowY - 2, arrowX + 4, arrowY - 2, arrowX, arrowY + 3);
    g.setColour(box.findColour(juce::ComboBox::arrowColourId).withAlpha(box.isEnabled() ? 1.0f : 0.5f));
    g.fillPath(arrow);
}

void DetroitLookAndFeel::drawPopupMenuItem(juce::Graphics& g, const juce::Rectangle<int>& area,
                                           bool isSeparator, bool isActive, bool isHighlighted,
                                           bool isTicked, bool hasSubMenu, const juce::String& text,
                                           const juce::String& shortcutKey, const juce::Drawable* icon,
                                           const juce::Colour* textColour)
{
    if (isSeparator)
    {
        g.setColour(borderColor);
        g.drawLine(area.getX() + 10, area.getCentreY(), area.getRight() - 10, area.getCentreY(), 1.0f);
        return;
    }

    juce::Rectangle<int> r(area);
    if (isHighlighted && isActive)
    {
        g.setColour(highlightColor);
        g.fillRect(r);
    }

    juce::Colour textCol = isActive ? textPrimary : textMuted;
    if (textColour != nullptr)
        textCol = *textColour;

    g.setColour(textCol);
    g.setFont(getDefaultFont(12.0f));
    g.drawText(text, r.reduced(10, 2), juce::Justification::centredLeft, true);

    if (hasSubMenu)
    {
        juce::Path arrow;
        arrow.addTriangle(r.getRight() - 12, r.getCentreY() - 4,
                          r.getRight() - 12, r.getCentreY() + 4,
                          r.getRight() - 6, r.getCentreY());
        g.setColour(textCol);
        g.fillPath(arrow);
    }
}

void DetroitLookAndFeel::drawButtonBackground(juce::Graphics& g, juce::Button& button,
                                              const juce::Colour& backgroundColour,
                                              bool shouldDrawButtonAsHighlighted,
                                              bool shouldDrawButtonAsDown)
{
    auto bounds = button.getLocalBounds().toFloat().reduced(1.0f);
    juce::Colour bg = backgroundColour;

    if (shouldDrawButtonAsDown)
        bg = bg.darker(0.3f);
    else if (shouldDrawButtonAsHighlighted)
        bg = bg.brighter(0.1f);

    g.setColour(bg);
    g.fillRoundedRectangle(bounds, 4.0f);

    // Border
    g.setColour(button.getToggleState() ? accentYellow : borderColor);
    g.drawRoundedRectangle(bounds, 4.0f, button.getToggleState() ? 2.0f : 1.0f);
}

void DetroitLookAndFeel::drawToggleButton(juce::Graphics& g, juce::ToggleButton& button,
                                          bool shouldDrawButtonAsHighlighted,
                                          bool shouldDrawButtonAsDown)
{
    auto bounds = button.getLocalBounds().toFloat();
    auto tickBounds = juce::Rectangle<float>(bounds.getX(), bounds.getCentreY() - 8, 16, 16);

    // Box
    g.setColour(backgroundLight);
    g.fillRoundedRectangle(tickBounds, 3.0f);
    g.setColour(button.getToggleState() ? accentYellow : borderColor);
    g.drawRoundedRectangle(tickBounds, 3.0f, button.getToggleState() ? 2.0f : 1.0f);

    // Tick
    if (button.getToggleState())
    {
        juce::Path tick;
        tick.addTriangle(tickBounds.getCentreX() - 3, tickBounds.getCentreY(),
                         tickBounds.getCentreX(), tickBounds.getCentreY() + 3,
                         tickBounds.getCentreX() + 4, tickBounds.getCentreY() - 3);
        g.setColour(accentYellow);
        g.fillPath(tick);
    }

    // Text
    if (!button.getButtonText().isEmpty())
    {
        g.setColour(textPrimary);
        g.setFont(getDefaultFont(12.0f));
        g.drawText(button.getButtonText(),
                   juce::Rectangle<int>(static_cast<int>(tickBounds.getRight() + 8), bounds.getY(),
                                        bounds.getWidth() - 24, bounds.getHeight()),
                   juce::Justification::centredLeft, true);
    }
}

void DetroitLookAndFeel::drawLabel(juce::Graphics& g, juce::Label& label)
{
    g.setColour(label.findColour(juce::Label::textColourId));
    g.setFont(getDefaultFont(label.getHeight() * 0.7f));
    g.drawText(label.getText(), label.getLocalBounds(), label.getJustificationType(), true);
}

void DetroitLookAndFeel::drawTabButton(juce::Graphics& g, juce::TabBarButton& button,
                                       bool isMouseOver, bool isMouseDown)
{
    auto bounds = button.getLocalBounds().toFloat();
    bool isActive = button.getTabIndex() == button.getTabbedComponent()->getCurrentTabIndex();

    // Background
    if (isActive)
    {
        g.setColour(backgroundMedium);
        g.fillRect(bounds);
        // Active indicator
        g.setColour(accentYellow);
        g.fillRect(bounds.getX(), bounds.getBottom() - 2, bounds.getWidth(), 2);
    }
    else if (isMouseOver)
    {
        g.setColour(highlightColor);
        g.fillRect(bounds);
    }
    else
    {
        g.setColour(backgroundDark);
        g.fillRect(bounds);
    }

    // Text
    g.setColour(isActive ? accentYellow : textSecondary);
    g.setFont(getDefaultFont(12.0f));
    g.drawText(button.getButtonText(), bounds.reduced(16, 4), juce::Justification::centred, true);
}

void DetroitLookAndFeel::drawScrollbar(juce::Graphics& g, juce::ScrollBar& scrollbar,
                                       int x, int y, int width, int height,
                                       bool isScrollbarVertical, int thumbStartPosition,
                                       int thumbSize, bool isMouseOver, bool isMouseDown)
{
    juce::Rectangle<float> track(x, y, width, height);
    g.setColour(backgroundDark);
    g.fillRect(track);

    juce::Rectangle<float> thumb;
    if (isScrollbarVertical)
        thumb = juce::Rectangle<float>(x + 2, thumbStartPosition + 2, width - 4, thumbSize - 4);
    else
        thumb = juce::Rectangle<float>(thumbStartPosition + 2, y + 2, thumbSize - 4, height - 4);

    juce::Colour thumbCol = accentYellowDim;
    if (isMouseDown) thumbCol = accentYellow;
    else if (isMouseOver) thumbCol = accentYellowDim.brighter(0.2f);

    g.setColour(thumbCol);
    g.fillRoundedRectangle(thumb, 2.0f);
}

void DetroitLookAndFeel::drawTooltip(juce::Graphics& g, const juce::String& text, int width, int height)
{
    juce::Rectangle<float> bounds(0, 0, width, height);
    g.setColour(backgroundMedium);
    g.fillRoundedRectangle(bounds, 4.0f);
    g.setColour(accentYellow);
    g.drawRoundedRectangle(bounds, 4.0f, 1.0f);

    g.setColour(textPrimary);
    g.setFont(getDefaultFont(11.0f));
    g.drawText(text, bounds.reduced(8, 4), juce::Justification::centred, true);
}