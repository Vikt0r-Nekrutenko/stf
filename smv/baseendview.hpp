#ifndef BASEENDVIEW_HPP
#define BASEENDVIEW_HPP

#include "baseview.hpp"

namespace stf { namespace smv {

class STF_EXPORT BaseEndView : public stf::smv::BaseView
{
public:
    BaseEndView(stf::smv::BaseModel *model);

    stf::smv::IView* update(const float dt);

    stf::smv::IView* keyEventsHandler(const int key);

    void show(stf::Renderer &renderer);
};

}}

#endif // BASEENDVIEW_HPP
