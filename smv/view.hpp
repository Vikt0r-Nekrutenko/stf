#ifndef VIEW_HPP
#define VIEW_HPP

#include <vector>
#include "box.hpp"
#include "imodel.hpp"
#include "input.hpp"

namespace stf { namespace smv {

class STF_EXPORT View
{
public:
    View(IModel *model);

    void addControl(Box* box)
    {
        m_controls.push_back(box);
    }

    virtual void show(Renderer &renderer)
    {
        for(Box *box : m_controls) {
            box->show(renderer);
        }

        renderer.drawPixel({m_model->pos.x, m_model->pos.y}, '*');
    }

    virtual ModelBaseState mouseEventsHandler(const MouseRecord& mr);
    virtual ModelBaseState keyEventsHandler(const int key);

protected:
    std::vector<Box *> m_controls;
    IModel *m_model = nullptr;
};

}}

#endif // VIEW_HPP
