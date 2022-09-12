#include "iview.hpp"
#include "imodel.hpp"

uint32_t stf::smv::IView::m_offset = 0xffffffff;

stf::smv::IView::IView(stf::smv::BaseModel* model)
  : m_model(model)
{}

void* stf::smv::IView::operator new(size_t size)
{
  void* ptr;
  if(m_offset != 0xffffffff) {
    ptr = _viewAllocator.allocate(size);
  } else {
    ptr = _viewAllocator.mem() + m_offset;
  }
  return ptr;
}

stf::smv::IView* stf::smv::IView::update(const float dt)
{
  return m_model->update(dt);
}

stf::smv::IView* stf::smv::IView::mouseEventsHandler(const stf::MouseRecord& mr)
{
  return m_model->mouseEventsHandler(mr);
}

stf::smv::IView* stf::smv::IView::keyEventsHandler(const int key)
{
  return m_model->keyEventsHandler(key);
}