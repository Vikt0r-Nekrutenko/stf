#ifndef EVENT_HPP
#define EVENT_HPP

#include "global.hpp"
#include "input.hpp"

namespace stf { namespace smv {

class View;

typedef void(View::*TMouseEventHandler)(const MouseRecord&);
typedef void(View::*TKeyEventHandler)(const InputRecord&);

class STF_EXPORT Event
{
public:
    inline void operator =(const TMouseEventHandler handler) { m_mouseHandler = handler; }
    inline void operator =(const TKeyEventHandler handler) { m_keyHandler = handler; }

    void operator()(View* sender, const MouseRecord& mr);
    void operator()(View* sender, const InputRecord& mr);

private:
    TMouseEventHandler m_mouseHandler = nullptr;
    TKeyEventHandler m_keyHandler = nullptr;
};

}}
#endif // EVENT_HPP
