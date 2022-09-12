#include "iview.hpp"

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