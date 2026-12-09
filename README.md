# Xiuxian

**UE 5.7 · C++ 第三人称动作游戏 · 单人开发 · 2026.08 – 2026.12**

一个从空工程开始、用来吃透 UE C++ 框架的独立项目：角色控制、近战连段、受击与死亡、
敌人 AI、HUD 与背包，逻辑全部写在 C++ 里（蓝图只负责配置与表现）。

![演示](docs/demo.gif)

> 代码 2,853 行 / 45 个文件 / 48 次提交 / 4 个月

---

## 玩法与控制

| 操作 | 按键 |
|---|---|
| 移动 | WASD |
| 视角 | 鼠标 |
| 冲刺 | Shift |
| 跳跃 | Space |
| 拾取 / 装备武器 | E |
| 攻击 | 鼠标左键 |

---

## 已实现

**角色与输入**

- Enhanced Input 驱动的移动、视角、冲刺、跳跃，速度随状态切换（走路 / 奔跑）
- 第三人称弹簧臂相机
- 武器拾取与装备：重叠检测 → 接口回调 → 装备后切换连段与动画

**战斗**

- 连段攻击：单个蒙太奇按 Section 分段，攻击键推进下一段
- 动画通知驱动武器碰撞体开关（`OnPlayMontageNotifyBegin`），判定窗口与动画对齐
- 受击：通过 `IGetHitInterface` 解耦攻击方与被击方，按受击方位选择四向硬直蒙太奇
- 死亡：死亡姿态枚举 + 死亡蒙太奇 + 延迟销毁
- 攻击与受击音效

**敌人 AI**

- `AIPerception` 视觉感知：视距 1000、视野角 90°，发现与丢失分离处理
- 行为树：巡逻选点 → 感知追击 → 攻击 → 受击 → 死亡，含 4 个自定义 BTTask
- 攻击范围使用 `SphereComponent` 重叠事件，不依赖动画通知做判定
- 丢失目标后延迟 2 秒取消追击，期间重新感知则清除计时器（防抖）
- 黑板由 C++ 写入，蓝图只做可视化

**UI 与数值**

- 玩家血量 HUD、敌人头顶血条（`WidgetComponent`），事件驱动更新不走 Tick
- C++ 构建的菜单与 HUD
- 属性组件：当前/最大生命、受击广播、死亡判断

**背包（独立插件）**

- `Plugins/Inventory` 是自写插件（未完成），可整体拖到其他工程复用

---

## 三个值得说的实现细节

**1. 受击方向靠接口解耦**
攻击方不必知道被打的是谁，只调 `IGetHitInterface::ExecuteGetHit(ImpactPoint, Hitter)`；
被击方自己算「攻击者在我的哪个方向」，映射到 Front / Back / Left / Right 四段蒙太奇。
新增可受击单位只需要实现接口，不改攻击方代码。

**2. 行为树任务的节点实例化**
自定义 BTTask 默认 `bCreateNodeInstance = false`，节点对象在所有 AI 之间共享。
凡是把状态存在成员变量里（比如持有蒙太奇回调、等待技能结束）的任务，构造函数里必须设
`bCreateNodeInstance = true`，否则第二个敌人进来会覆盖第一个的缓存，表现为「有的敌人站着不动」，
且不报错。

**3. 生命周期与委托解绑**
所有 `Cast` 与外部指针访问前统一 `IsValid`；`BeginPlay` 里的委托绑定在 `EndPlay` 里成对
`RemoveAll(this)`，且提前 return 的分支不会跳过解绑——否则 Actor 销毁后回调会崩。

---

## 工程结构

```
Source/Xiuxian/
├── Character/    角色、控制器、状态枚举
├── Component/    战斗、属性、感知、AI 控制器、血条组件
├── Enemy/        敌人 + AI/Task（4 个自定义行为树任务）
├── AnimInstance/ 角色与敌人的动画实例
├── HUD/          菜单、玩家血条、敌人血条
├── Interface/    受击接口
└── Item/         武器
Plugins/Inventory/ 自写背包插件
Content/
├── Blueprint/     蓝图与数据配置
├── Asset/         模型、动画、音效
├── Map/           TestWorld（功能测试场）
└── InventoryAsset/
```

---

## 运行

**依赖**

- Unreal Engine **5.7**
- Visual Studio 2022（含「使用 C++ 进行游戏开发」工作负载）

**步骤**

1. 右键 `Xiuxian.uproject` → **Generate Visual Studio project files**
2. VS 打开 `Xiuxian.sln`，配置 **Development Editor**，编译
3. 双击 `Xiuxian.uproject`，打开 `Content/Map/TestWorld`

> 仓库约 228 MB，其中 `Content/Asset` 占 108 MB，首次 clone 需要几分钟。

---

## 已知边界

诚实列出没做的部分：

- **单机**。未做网络复制，所有逻辑在本地执行。
- **未使用 GAS**。属性、伤害、状态为自实现组件，没有 `AbilitySystemComponent`。
- **闪避未实现**。状态枚举里预留了 `Dodging`，但没有动作与无敌帧逻辑。
- **死亡没有布娃娃**，只有死亡蒙太奇。
- **关卡是功能测试场**（`TestWorld`），不是关卡设计。

## 下一步

1. 把属性与战斗迁移到 GAS：一个 `AttributeSet`、攻击与受击各一个 `GameplayAbility`、
   一个 `GameplayCue`
2. 改为 Listen Server 双窗口，先只同步血量与受击

---

## 第三方资源

- 动画：Mixamo
- 其余模型、音效来自公开资源包，版权归各自作者，仅用于学习与演示

`Source/` 与 `Plugins/Inventory/` 下的 C++ 代码为本人编写。

## 许可

代码可自由阅读与参考；第三方资源不在许可范围内。
