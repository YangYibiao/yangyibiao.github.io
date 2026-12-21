/* celsius.c: 现场演示预处理 —— #define 在编译前做文本替换 */
#define FREEZING_PT 32.0
#define SCALE_FACTOR (5.0 / 9.0)

double to_celsius(double fahr)
{
  return (fahr - FREEZING_PT) * SCALE_FACTOR;
}
