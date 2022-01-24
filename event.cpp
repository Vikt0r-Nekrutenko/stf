#include "event.hpp"
#include <functional>

void stf::smv::Event::operator()(View *sender, const MouseRecord &mr)
{
    if(m_mouseHandler != nullptr) {
        (sender->*m_mouseHandler)(mr);
    } else throw std::bad_function_call();
}

void stf::smv::Event::operator()(View *sender, const InputRecord &mr)
{
    if(m_keyHandler != nullptr) {
        (sender->*m_keyHandler)(mr);
    } else throw std::bad_function_call();
}
