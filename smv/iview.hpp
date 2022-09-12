#include "fieldsallocator.hpp"
#include "renderer.hpp"

namespace stf { namespace smv {
  
  sdb::DynamicFieldsAllocator _viewAllocator;
  
  class IView
  {
    public:
      
    protected:
      static uint32_t m_offset;
  };
}}