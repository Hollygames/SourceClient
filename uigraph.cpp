#include "uigraph.h"
#include <framework/graphics/drawqueue.h>
#include <framework/graphics/textrender.h>
#include <framework/graphics/fontmanager.h>
#include <framework/core/eventdispatcher.h>

UIGraph::UIGraph()
{
}

void UIGraph::drawSelf(Fw::DrawPane drawPane)
{
    if (drawPane != Fw::ForegroundPane)
        return;

    UIWidget::drawSelf(drawPane);

    Rect dest = getPaddingRect();

    float offsetX = dest.left();
    float offsetY = dest.top();
    size_t elements = std::min<size_t>(m_values.size(), dest.width() / (m_width * 2) - 1);
    size_t start = m_values.size() - elements;
    int minVal = 0xFFFFFF, maxVal = -0xFFFFFF;
    for (size_t i = start; i < m_values.size(); ++i) {
        if (minVal > m_values[i])
            minVal = m_values[i];
        if (maxVal < m_values[i])
            maxVal = m_values[i];
    }
    // round
    maxVal = (1 + maxVal / 10) * 10;
    minVal = (minVal / 10) * 10;
    float step = (float)(dest.height()) / std::max<float>(1, (maxVal - minVal));
    std::vector<Point> points;
    for (size_t i = start, j = 0; i < m_values.size(); ++i) {
        points.push_back(Point(offsetX + j * m_width, offsetY + 1 + (maxVal - m_values[i]) * step));
        j += 2;
    }

    if (elements > 0) {
        g_drawQueue->addLine(points, m_width, m_color);
        if (!m_title.empty())
            g_drawQueue->addText(m_font, m_title, dest, Fw::AlignTopCenter); // Título principal no topo central

        if (!m_title2.empty()) {
            // Ajusta a posição do title2 para aparecer abaixo do title
            Rect title2Dest = dest;
            title2Dest.setTop(dest.top() + 30); // Desloca o title2 20 pixels para baixo
            g_drawQueue->addText(m_font, m_title2, title2Dest, Fw::AlignTopCenter); // Título secundário abaixo do principal
        }

        if (!m_title3.empty()) {
            // Ajusta a posição do title3 para aparecer abaixo do title
            Rect title3Dest = dest;
            title3Dest.setTop(dest.top() + 30); // Desloca o title3 20 pixels para baixo
            g_drawQueue->addText(m_font, m_title3, title3Dest, Fw::AlignTopCenter); // Título secundário abaixo do principal
        }

        if (!m_title4.empty()) {
            // Ajusta a posição do title4 para aparecer abaixo do title
            Rect title4Dest = dest;
            title4Dest.setTop(dest.top() + 30); // Desloca o title4 20 pixels para baixo
            g_drawQueue->addText(m_font, m_title4, title4Dest, Fw::AlignTopCenter); // Título secundário abaixo do principal
        }

        if (m_showLabes) {
            g_drawQueue->addText(m_font, std::to_string(m_values.back()), dest, Fw::AlignTopRight);
            g_drawQueue->addText(m_font, std::to_string(maxVal), dest, Fw::AlignTopLeft);
            g_drawQueue->addText(m_font, std::to_string(minVal), dest, Fw::AlignBottomLeft);
        }
    }
}

void UIGraph::clear()
{
    m_values.clear();
}

void UIGraph::addValue(int value, bool ignoreSmallValues)
{
    if (ignoreSmallValues) {
        if (!m_values.empty() && m_values.back() <= 2 && value <= 2 && ++m_ignores <= 10)
            return;
        m_ignores = 0;
    }
    m_values.push_back(value);
    while (m_values.size() > m_capacity)
        m_values.pop_front();
}

void UIGraph::onStyleApply(const std::string& styleName, const OTMLNodePtr& styleNode)
{
    UIWidget::onStyleApply(styleName, styleNode);

    for (const OTMLNodePtr& node : styleNode->children()) {
        if (node->tag() == "line-width")
            setLineWidth(node->value<int>());
        else if (node->tag() == "capacity")
            setCapacity(node->value<int>());
        else if (node->tag() == "title")
            setTitle(node->value<std::string>());
        else if (node->tag() == "title2") // Adiciona suporte para title2
            setTitle2(node->value<std::string>());
        else if (node->tag() == "title3") // Adiciona suporte para title2
            setTitle3(node->value<std::string>());
        else if (node->tag() == "title4") // Adiciona suporte para title4
            setTitle4(node->value<std::string>());
        else if (node->tag() == "show-labels")
            setShowLabels(node->value<bool>());
    }
}