#include "view.hpp"
#include <functional>

stf::smv::View::View(IModel *model)
    : m_model(model)
{}

stf::smv::View::~View()
{
    for(Box* c : m_controls) {
        delete c;
    }
}

stf::smv::ModelBaseState stf::smv::View::mouseEventsHandler(const MouseRecord &mr)
{
    for(Box* control : m_controls) {
        if(control->isOverlapped({mr.x, mr.y})) {
            try {
                switch(mr.type) {
                case MouseInputType::leftPressed:
                    return (ModelBaseState)control->onClickHandler(this, mr);
                case MouseInputType::rightPressed:
                    return (ModelBaseState)control->onClickHandler(this, mr);
                case MouseInputType::wheelPressed:
                    return (ModelBaseState)control->onClickHandler(this, mr);
                case MouseInputType::buttonReleased:
                    break;
                case MouseInputType::wheelUp:
                    break;
                case MouseInputType::wheelDown:
                    break;
                }
            } catch (const std::bad_function_call& ex) { }
        }
    }
    return m_model->mouseEventsHandler(mr);
}

stf::smv::ModelBaseState stf::smv::View::keyEventsHandler(const int key)
{
    return m_model->keyEventsHandler(key);
}

void stf::smv::View::show(Renderer &renderer)
{
    for(Box *box : m_controls) {
        box->show(renderer);
    }
}
