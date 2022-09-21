#ifndef IVIEW_HPP
#define IVIEW_HPP

#include "fieldsallocator.hpp"
#include "renderer.hpp"
#include "input.hpp"
#include "box.hpp"

namespace stf { namespace smv {
  
  class BaseModel;
  
  class STF_EXPORT IView
  {
    public:
      IView(BaseModel* model);
      virtual ~IView();
      void* operator new(size_t size);
      virtual void show(Renderer &renderer) = 0;
      virtual IView* update(const float dt);
      virtual IView* mouseEventsHandler(const stf::MouseRecord& mr);
      virtual IView* keyEventsHandler(const int key);
      virtual bool isContinue() const { return true; }

    protected:
      std::vector<Box *> m_controls;
      BaseModel* m_model = nullptr; 
      static uint32_t m_offset;
  };
}}
#endif // IVIEW_HPP