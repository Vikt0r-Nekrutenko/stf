#ifndef EVENT_HPP
#define EVENT_HPP

#include "global.hpp"
#include "input.hpp"

namespace stf { namespace smv {

class BaseView;

typedef uint8_t(BaseView::*TMouseEventHandler)(const MouseRecord&);
typedef uint8_t(BaseView::*TKeyEventHandler)(const InputRecord&);

class STF_EXPORT Event
{
public:
    Event(TMouseEventHandler meh);
    Event(TKeyEventHandler keh);

    inline void operator =(const TMouseEventHandler handler) { m_mouseHandler = handler; }
    inline void operator =(const TKeyEventHandler handler) { m_keyHandler = handler; }

    uint8_t operator()(BaseView* sender, const MouseRecord& mr);
    uint8_t operator()(BaseView* sender, const InputRecord& mr);

private:
    TMouseEventHandler m_mouseHandler = nullptr;
    TKeyEventHandler m_keyHandler = nullptr;
};

}}
#endif // EVENT_HPP
