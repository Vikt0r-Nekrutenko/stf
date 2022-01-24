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

    void inc(const MouseRecord& mr)
    {
        m_model->n++;
    }

    virtual void show(Renderer &renderer)
    {
        for(Box *box : m_controls) {
            box->show(renderer);
        }
    }

    virtual void mouseEventsHandler(const MouseRecord& mr);

//protected:
    std::vector<Box *> m_controls;
    IModel *m_model = nullptr;
};

}}

#endif // VIEW_HPP
