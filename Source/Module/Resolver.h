
/**
 * @brief
 * Resolver->Container
 */

struct Container {
  template <typename T> T *resolve();
};

struct Resolver {

  Container *container;
  Resolver *Constructor(Container *container) {
    this->container = container;
    return this;
  }

  Resolver *function(void *ptr) { return this; }
  Resolver *field(void *ptr) { return this; }
  Resolver *Method(void *functionPtr) { return this; }
  Resolver *Property(void *functionPtr) { return this; }
};
