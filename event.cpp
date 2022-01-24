#include "event.hpp"
#include "functional"

void stf::smv::Event::operator =(const TMouseEventHandler handler)
{
    m_mouseHandler = handler;
}

void stf::smv::Event::operator()(View *sender, const MouseRecord &mr)
{
    if(m_mouseHandler != nullptr) {
        (sender->*m_mouseHandler)(mr);
    } else throw std::bad_function_call();
}
