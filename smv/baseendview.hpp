#ifndef BASEENDVIEW_HPP
#define BASEENDVIEW_HPP

#include "baseview.hpp"

namespace stf { namespace smv {

class STF_EXPORT BaseEndView : public stf::smv::BaseView
{
public:
    BaseEndView(stf::smv::BaseModel *model);

    stf::smv::ModelBaseState update(const float dt);

    stf::smv::ModelBaseState keyEventsHandler(const int key);

    void show(stf::Renderer &renderer);
};

}}

#endif // BASEENDVIEW_HPP
