#ifndef UIGRAPH_H
#define UIGRAPH_H

#include "declarations.h"
#include <framework/ui/uiwidget.h>

class UIGraph : public UIWidget {
public:
    UIGraph();

    void drawSelf(Fw::DrawPane drawPane);

    void clear();
    void addValue(int value, bool ignoreSmallValues = false);
    void setLineWidth(int width)
    {
        m_width = width;
    }
    void setCapacity(int capacity)
    {
        m_capacity = capacity;
    }
    void setTitle(const std::string& title)
    {
        m_title = title;
    }
    void setTitle2(const std::string& title2)
    {
        m_title2 = title2;
    }
    void setTitle3(const std::string& title3)
    {
        m_title3 = title3;
    }
    void setTitle4(const std::string& title4)
    {
        m_title4 = title4;
    }
    void setShowLabels(bool value)
    {
        m_showLabes = value;
    }

protected:
    void onStyleApply(const std::string& styleName, const OTMLNodePtr& styleNode);

private:
    std::string m_title;
    std::string m_title2;
    std::string m_title3;
    std::string m_title4;
    size_t m_capacity = 100;
    size_t m_ignores = 0;
    int m_width = 1;
    bool m_showLabes = true;
    std::deque<int> m_values;
};

#endif