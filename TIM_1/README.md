## 实现目标
通过定时器实现1Hz的LED闪烁
## 注意事项
- 和外部中断不同，TIM需要在main函数中初始化TIM。外部中断EXTI不需要是因为他在GPIO中初始化了。
- Cube中需要设置PSC和ARR来决定TIM的频率。