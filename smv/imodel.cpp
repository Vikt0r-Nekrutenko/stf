#include "imodel.hpp"

stf::smv::ModelBaseState stf::smv::BaseModel::keyEventsHandler(const int key)
{
    if (key == 'p') {
        return changeActiveState();
    } else if(key == 'x') {
        return ModelBaseState::end;
    }
    return ModelBaseState::none;
}

stf::smv::ModelBaseState stf::smv::BaseModel::mouseEventsHandler(const MouseRecord &mr)
{
    return ModelBaseState::none;
}

stf::smv::ModelBaseState stf::smv::BaseModel::changeActiveState()
{
    return state = state == ModelBaseState::pause ?
                ModelBaseState::start :
                ModelBaseState::pause;
}
