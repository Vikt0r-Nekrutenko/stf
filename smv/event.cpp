#include "event.hpp"
#include "iview.hpp"
#include <functional>

stf::smv::Event::Event(TMouseEventHandler meh)
    : m_mouseHandler(meh)
{}

stf::smv::Event::Event(TKeyEventHandler keh)
    : m_keyHandler(keh)
{}

stf::smv::IView* stf::smv::Event::operator ()(IView *sender, const MouseRecord &mr)
{
    if(m_mouseHandler != nullptr) {
        return (sender->*m_mouseHandler)(sender, mr);
    } else throw std::bad_function_call();
}

stf::smv::IView* stf::smv::Event::operator()(IView *sender, const char &mr)
{
    if(m_keyHandler != nullptr) {
        return (sender->*m_keyHandler)(sender, mr);
    } else throw std::bad_function_call();
}
