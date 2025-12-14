# 单元测试说明

## 测试列表

### 1. test_ballistic - 弹道解算器测试
测试内容：
- 静止目标弹道解算
- 运动目标弹道解算
- 性能测试（1000次解算）

运行：
```bash
cd tests
mkdir build && cd build
cmake ..
make
./test_ballistic
```

### 2. test_ekf - EKF滤波器测试
测试内容：
- 初始化测试
- 预测和更新测试
- 提前预测测试
- 陀螺运动检测测试

运行：
```bash
./test_ekf
```

## 测试结果要求

所有测试都应该输出：
```
✅ 所有测试通过！
```

如果测试失败，会显示详细错误信息。

## 性能基准

- 弹道解算: < 100μs/次
- EKF预测: < 50μs/次
- EKF更新: < 100μs/次

## 持续集成

建议在每次修改后运行测试：
```bash
cd tests/build
make && ./test_ballistic && ./test_ekf
```

