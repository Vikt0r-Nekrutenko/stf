#include "fieldsallocator.hpp"
#include "renderer.hpp"

namespace stf { namespace smv {
  
  sdb::DynamicFieldsAllocator _viewAllocator;
  
  class IView
  {
    public:
      void* operator new(size_t size);
      virtual void show(Renderer &renderer) = 0;
      virtual IView* update(const float dt) = 0;
      virtual IView* mouseEventsHandler(const MouseRecord& mr);
      virtual IView* keyEventsHandler(const int key);

    protected:
      static uint32_t m_offset;
  };
}}