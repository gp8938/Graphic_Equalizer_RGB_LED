#ifndef TEST_STUB_FASTGPIO_H
#define TEST_STUB_FASTGPIO_H

struct FastGPIO {
  template <int PIN>
  struct Pin {
    static void setOutput(int) {}
  };
};

#endif
