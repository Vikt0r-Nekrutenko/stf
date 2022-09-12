#ifndef BASEMENUVIEW_HPP
#define BASEMENUVIEW_HPP

#include "iview.hpp"

namespace stf { namespace smv {

class STF_EXPORT BaseMenuView : public stf::smv::BaseView
{
public:
    BaseMenuView(stf::smv::BaseModel *model);

    stf::smv::IView* update(const float dt) override;

    stf::smv::IView* keyEventsHandler(const int key) override;

    void show(stf::Renderer &renderer) override;
};

}}
#endif // BASEMENUVIEW_HPP
