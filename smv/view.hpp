#ifndef VIEW_HPP
#define VIEW_HPP

#include <vector>
#include "box.hpp"

namespace stf { namespace smv {

class Model;

class View
{
public:
    View(Model *model);

    virtual void show(Renderer &renderer)
    {
        for(Box& box : m_controls) {
            box.show(renderer);
        }
    }

protected:
    std::vector<Box> m_controls;
    Model *m_model = nullptr;
};

}}

#endif // VIEW_HPP
