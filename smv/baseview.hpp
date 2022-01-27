#ifndef BASEVIEW_H
#define BASEVIEW_H

#include <vector>
#include "box.hpp"
#include "input.hpp"
#include "imodel.hpp"

namespace stf { namespace smv {

class STF_EXPORT BaseView
{
public:
    BaseView(IModel *model);
    virtual ~BaseView();

    virtual void show(Renderer &renderer);
    virtual ModelBaseState update(const float dt) = 0;
    virtual ModelBaseState mouseEventsHandler(const MouseRecord& mr);
    virtual ModelBaseState keyEventsHandler(const int key);

protected:
    std::vector<Box *> m_controls;
    IModel *m_model = nullptr;
};

}}

#endif // BASEVIEW_H
