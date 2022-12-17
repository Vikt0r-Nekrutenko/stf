#include "iview.hpp"
#include "core/stf_utils.h"
#include "imodel.hpp"
#include <functional>
#include "fieldsallocator.hpp"

uint32_t stf::smv::IView::m_offset = 0xffffffff;
stf::sdb::DynamicFieldsAllocator _viewAllocator;

stf::smv::IView::IView(stf::smv::BaseModel* model)
  : m_model(model)
{}

stf::smv::IView::~IView()
{
  for(Box* c : m_controls) {
      delete c;
  }
}

void* stf::smv::IView::operator new(size_t size)
{
  void* ptr;
  if(m_offset == 0xffffffff) {
    ptr = _viewAllocator.allocate(size);
  } else {
    ptr = _viewAllocator.mem() + m_offset;
  }
  return ptr;
}

stf::smv::IView* stf::smv::IView::update(const float dt)
{
  return m_model->update(this, dt);
}

stf::smv::IView* stf::smv::IView::mouseEventsHandler(const stf::MouseRecord& mr)
{
  for(Box* control : m_controls) {
    if(control->isOverlapped({mr.x, mr.y})) {
      try {
        switch(mr.type) {
        case STF_MOUSE_EVENT_leftPressed:
            return control->onClickHandler(this, mr);
        case STF_MOUSE_EVENT_rightPressed:
            return control->onClickHandler(this, mr);
        case STF_MOUSE_EVENT_wheelPressed:
            return control->onClickHandler(this, mr);
        case STF_MOUSE_EVENT_buttonReleased:
            break;
        case STF_MOUSE_EVENT_wheelUp:
            break;
        case STF_MOUSE_EVENT_wheelDown:
            break;
        }
      } catch (const std::bad_function_call& ex) { }
    }
  }
  return m_model->mouseEventsHandler(this, mr);
}

stf::smv::IView* stf::smv::IView::keyEventsHandler(const int key)
{
  return m_model->keyEventsHandler(this, key);
}

void stf::smv::IView::show(stf::Renderer& renderer)
{
  for(Box *box : m_controls) {
    box->show(renderer);
  }
}
