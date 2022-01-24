#ifndef EVENT_HPP
#define EVENT_HPP

#include "global.hpp"
#include "input.hpp"

namespace stf { namespace smv {

class View;

typedef void(View::*TMouseEventHandler)(const MouseRecord&);

class STF_EXPORT Event
{
public:
    void operator =(const TMouseEventHandler handler);

    void operator()(View* sender, const MouseRecord& mr);

private:
    TMouseEventHandler m_mouseHandler = nullptr;
};

}}
#endif // EVENT_HPP
