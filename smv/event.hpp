#ifndef EVENT_HPP
#define EVENT_HPP

#include "global.hpp"
#include "input.hpp"

namespace stf { namespace smv {

class IView;

typedef IView*(IView::*TMouseEventHandler)(IView* sender, const MouseRecord&);
typedef IView*(IView::*TKeyEventHandler)(IView* sender, const InputRecord&);

class STF_EXPORT Event
{
public:
    Event(TMouseEventHandler meh);
    Event(TKeyEventHandler keh);

    inline void operator =(const TMouseEventHandler handler) { m_mouseHandler = handler; }
    inline void operator =(const TKeyEventHandler handler) { m_keyHandler = handler; }

    IView* operator()(IView* sender, const MouseRecord& mr);
    IView* operator()(IView* sender, const InputRecord& mr);

private:
    TMouseEventHandler m_mouseHandler = nullptr;
    TKeyEventHandler m_keyHandler = nullptr;
};

}}
#endif // EVENT_HPP
