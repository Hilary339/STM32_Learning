## 实现功能
通过SW5按钮控制LED8的亮暗

- 如果按下SW5，则LED8常亮
- 如果松开SW5，则LED8以1s为周期闪烁
## 知识点
- 在 `/Core/Src/gpio.c`下查看引脚信息和初始状态
- GPIO基本函数：Write,Read,Toggle
- 延迟函数Delay
