#include "view.hpp"

stf::smv::View::View(IModel *model)
    : m_model(model)
{

}

void stf::smv::View::mouseEventsHandler(const MouseRecord &mr)
{
    for(Box* control : m_controls) {
        if(control->isOverlapped({mr.x, mr.y})) {
            try {
                switch(mr.type) {
                case MouseInputType::leftPressed:
                    control->onClickHandler(mr);
                    break;
                case MouseInputType::rightPressed:
                    control->onClickHandler(mr);
                    break;
                case MouseInputType::wheelPressed:
                    control->onClickHandler(mr);
                    break;
                case MouseInputType::buttonReleased:
                    break;
                case MouseInputType::wheelUp:
                    break;
                case MouseInputType::wheelDown:
                    break;
                }

                control->onClickHandler(mr);
            } catch (const std::bad_function_call& ex) { }
        }
    }
}
