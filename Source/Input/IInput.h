#include <Core/IService.h>

/**
 * Abstract Input handling
 *
 */
class InputSystem : public IService {

public:
  virtual ~InputSystem() = default;

  // 엔진이 초기화될 때 호출 (여기서 다른 컴포넌트를 찾거나 초기 설정을 합니다)
  virtual void onInit(ServiceProvider *engine) override = 0;
  
};