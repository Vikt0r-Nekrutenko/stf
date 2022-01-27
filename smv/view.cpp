#include "view.hpp"
#include <functional>

stf::smv::View::View(IModel *model)
    : m_model(model)
{

}

stf::smv::ModelBaseState stf::smv::View::mouseEventsHandler(const MouseRecord &mr)
{
    for(Box* control : m_controls) {
        if(control->isOverlapped({mr.x, mr.y})) {
            try {
                switch(mr.type) {
                case MouseInputType::leftPressed:
                    control->onClickHandler(this, mr);
                    break;
                case MouseInputType::rightPressed:
                    control->onClickHandler(this, mr);
                    break;
                case MouseInputType::wheelPressed:
                    control->onClickHandler(this, mr);
                    break;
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
