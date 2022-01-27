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
    BaseView(BaseModel *model);
    virtual ~BaseView();

    virtual void show(Renderer &renderer);
    virtual ModelBaseState update(const float dt) = 0;
    virtual ModelBaseState mouseEventsHandler(const MouseRecord& mr);
    virtual ModelBaseState keyEventsHandler(const int key);

    template<class ModelT> ModelT *model()
    {
        return dynamic_cast<ModelT*>(m_model);
    }

protected:
    std::vector<Box *> m_controls;

private:
    BaseModel *m_model = nullptr;
};

}}

#endif // BASEVIEW_H
