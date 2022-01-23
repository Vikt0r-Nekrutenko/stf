#ifndef VIEW_HPP
#define VIEW_HPP

namespace stf { namespace smv {

class Model;

class View
{
public:
    View(Model *model);

protected:
    Model *m_model = nullptr;
};

}}

#endif // VIEW_HPP
