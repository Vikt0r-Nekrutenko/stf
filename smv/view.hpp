#ifndef VIEW_HPP
#define VIEW_HPP

#include <vector>
#include "box.hpp"
#include "input.hpp"
#include "imodel.hpp"

namespace stf { namespace smv {

class STF_EXPORT View
{
public:
    View(IModel *model);
    virtual ~View();

    virtual void show(Renderer &renderer);
    virtual ModelBaseState update(const float dt) = 0;
    virtual ModelBaseState mouseEventsHandler(const MouseRecord& mr);
    virtual ModelBaseState keyEventsHandler(const int key);

protected:
    std::vector<Box *> m_controls;
    IModel *m_model = nullptr;
};

class MenuView : public View
{
public:
    MenuView(IModel *model) : View(model)
    {
        m_controls.push_back(new Box({10, 3}, {2,2}, "start", (TMouseEventHandler)&MenuView::onStartBtnClick));
        m_controls.push_back(new Box({10, 3}, {2,5}, "end", (TMouseEventHandler)&MenuView::onEndBtnClick));
    }

    ModelBaseState onStartBtnClick(const MouseRecord& mr)
    {
        return ModelBaseState::start;
    }

    ModelBaseState onEndBtnClick(const MouseRecord& mr)
    {
        return ModelBaseState::exit;
    }

    ModelBaseState update(const float dt) override { return ModelBaseState::none; }
};

class GameView : public View
{
public:
    GameView(IModel *model) : View(model) {}

    ModelBaseState update(const float dt) override
    {
        return m_model->update(dt);
    }

    void show(Renderer &renderer) override
    {
        renderer.drawPixel({m_model->pos.x, m_model->pos.y}, '*');
    }
};

}}

#endif // VIEW_HPP
