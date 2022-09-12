#ifndef IVIEW_HPP
#define IVIEW_HPP

#include "fieldsallocator.hpp"
#include "renderer.hpp"
#include "input.hpp"

namespace stf { namespace smv {
  
  sdb::DynamicFieldsAllocator _viewAllocator;
  
  class BaseModel;
  
  class IView
  {
    public:
      IView(BaseModel* model);
      virtual ~IView() = default;
      void* operator new(size_t size);
      virtual void show(Renderer &renderer) = 0;
      virtual IView* update(const float dt);
      virtual IView* mouseEventsHandler(const stf::MouseRecord& mr);
      virtual IView* keyEventsHandler(const int key);

    protected:
      BaseModel* m_model = nullptr; 
      static uint32_t m_offset;
  };
}}
#endif // IVIEW_HPP