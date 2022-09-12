#ifndef BASEENDVIEW_HPP
#define BASEENDVIEW_HPP

#include "IView.hpp"

namespace stf { namespace smv {

class STF_EXPORT BaseEndView : public stf::smv::IView
{
public:
    BaseEndView(stf::smv::BaseModel *model);

    stf::smv::IView* update(const float dt);

    stf::smv::IView* keyEventsHandler(const int key);

    void show(stf::Renderer &renderer);
};

}}

#endif // BASEENDVIEW_HPP
