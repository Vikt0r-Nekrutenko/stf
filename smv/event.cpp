#include "event.hpp"
#include <functional>

stf::smv::Event::Event(TMouseEventHandler meh)
    : m_mouseHandler(meh)
{}

stf::smv::Event::Event(TKeyEventHandler keh)
    : m_keyHandler(keh)
{}

uint8_t stf::smv::Event::operator ()(BaseView *sender, const MouseRecord &mr)
{
    if(m_mouseHandler != nullptr) {
        return (sender->*m_mouseHandler)(mr);
    } else throw std::bad_function_call();
}

uint8_t stf::smv::Event::operator()(BaseView *sender, const InputRecord &mr)
{
    if(m_keyHandler != nullptr) {
        return (sender->*m_keyHandler)(mr);
    } else throw std::bad_function_call();
}
