# GASCombat

> 基于 Unreal Engine 5.4 与 Gameplay Ability System（GAS）的 3D 动作 RPG 战斗框架 —— 个人独立项目

![UE](https://img.shields.io/badge/Unreal%20Engine-5.4-0E1128?logo=unrealengine&logoColor=white)
![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white)
![GAS](https://img.shields.io/badge/GAS-Gameplay%20Ability%20System-1F4E79)
![License](https://img.shields.io/badge/License-MIT-green)

围绕「输入 → 能力 → 命中 → 属性 → 受击 / 死亡」这条链路，从零搭建的一套**数据驱动、服务器权威**的动作战斗框架。连招、技能、属性派生均可配置，新增内容以 `DataAsset` / `GameplayEffect` 为主，核心代码不需要改动。

> An action-RPG combat framework built from scratch with UE 5.4 and GAS: input-to-ability mapping, combo chain with input buffering, server-authoritative hit detection, MotionWarping with wall detection, attribute derivation via MMC, and a replicated hit-react / death pipeline.

---

## 目录

- [演示](#演示)
- [功能特性](#功能特性)
- [技术架构](#技术架构)
- [核心实现](#核心实现)
- [操作说明](#操作说明)
- [快速开始](#快速开始)
- [项目结构](#项目结构)
- [设计取舍](#设计取舍)
- [已知问题与路线图](#已知问题与路线图)
- [第三方资源](#第三方资源)
- [License](#license)

---

## 演示

> 演示视频与 GIF 待补充（录制方案见 `Docs/Demo制作方案.md`）。

<!-- 录制完成后替换为实际资源：
![demo](Docs/media/demo.gif)
-->

| 场景 | 说明 |
|---|---|
| 三段连招 | 蒙太奇 Section 衔接 + 输入缓冲 + 顿帧 / 飘字 / 特效 |
| 近战吸附 | MotionWarping 对齐最近敌人，贴墙不穿模 |
| 多目标命中 | 一次挥砍命中多个目标，去重后逐个结算 |
| 四方向受击 | 服务器点积判向，客户端按数据资产选蒙太奇 |
| 死亡与回收 | 幂等锁存 + 双端表现，敌人 3s 回收、玩家 3s 重生 |
| 属性面板 | 数据驱动条目，MMC 派生数值实时刷新 |

---

## 功能特性

| 模块 | 功能 | 状态 |
|---|---|---|
| 输入 | Enhanced Input → InputTag → 能力激活，数据驱动按键映射 | ✅ |
| 连招 | DataAsset 配置三段连招，Section 跳转、Combo Window、输入缓冲 | ✅ |
| 武器 | 双刀 / 合体刀两种形态，GE + Tag 切换，共用同一套能力 | ✅ |
| 命中 | 服务器球形扫描、TSet 去重、队伍 / 无敌 / 尸体过滤 | ✅ |
| 位移 | MotionWarping 吸附 + 射线检测防穿墙 | ✅ |
| 技能 | E / F / R 技能、闪避、剑气投射物 | ⚠️ E 与闪避可用，F/R 主要播蒙太奇 |
| 属性 | 8 项属性、复制与钳制、最大生命 / 法力、攻击、护甲、暴击、回蓝等次要属性由 MMC 派生 | ✅ |
| 表现 | 四方向受击、顿帧、伤害飘字、Niagara 特效与音效 | ✅ |
| 死亡 | 幂等锁存、双端表现分层、敌人回收、玩家重生 | ✅ |
| UI | WidgetController + AttributeInfo 数据驱动、3D 血条 | ✅ |
| 网络 | PlayerState / Character 双 ASC、属性复制、RPC；Listen Server 复制已实现 | ⚠️ 单机可运行，双端联调与压测未完成 |
| 成长 | 经验、等级、属性点、升级重算 | 🚧 设计中 |
| AI | 敌人行为树 / 追击 / 攻击 | 🚧 未开始 |

---

## 技术架构

```mermaid
flowchart LR
    A[Enhanced Input<br/>InputAction + IMC] --> B[GASPlayerController<br/>InputTag]
    B --> C[UGASAbilitySystemComponent<br/>TryActivateAbility]
    C --> D[GameplayAbility<br/>GA_MeleeAttack / E / F / R]
    D --> E[AnimNotify<br/>Combo Window / DamageFrame]
    E --> F[Server: SweepMultiByChannel<br/>过滤 + 去重]
    F --> G[GameplayEffect<br/>SetByCaller 倍率]
    G --> H[UGASAttributeSet<br/>PostGameplayEffectExecute]
    H --> I[受击 / 死亡<br/>委托 + 多播]
    H --> J[WidgetController<br/>委托刷新 UI]
```

分三层：

- **输入层**：`Enhanced Input` 把按键映射成 `GameplayTag`，`GASAbilitySystemComponent` 按 Tag 激活能力。
- **能力层**：服务器做命中判定、伤害结算、受击/死亡判定；客户端只发输入、播表现。
- **表现层**：属性复制、`NetMulticast` 驱动动画、特效、UI，不参与结算。

---

## 核心实现

### 1. 输入 → 能力

`GASPlayerController` 用 `UGASInputComponent` 绑定 `InputAction`，把 Tag 传给 ASC；ASC 遍历能力列表，匹配 `DynamicAbilityTags` 后激活。

```cpp
// GASAbilitySystemComponent.cpp
void UGASAbilitySystemComponent::AbilityInputTagHeld(FGameplayTag InputTag)
{
    for (FGameplayAbilitySpec& Spec : GetActivatableAbilities())
    {
        if (Spec.DynamicAbilityTags.HasTag(InputTag))
        {
            AbilitySpecInputPressed(Spec);
            if (!Spec.IsActive())
            {
                TryActivateAbility(Spec.Handle);
            }
        }
    }
}
```

→ [`GASAbilitySystemComponent.cpp`](Source/GASCombat/Private/AbilitySystem/GASAbilitySystemComponent.cpp)

### 2. 连招与输入缓冲

`ComboDataAsset` 配置每段的蒙太奇、Section、伤害倍率；动画通知打开/关闭 Combo Window，并发出命中帧事件。窗口内按键会被缓冲，窗口关闭时若已缓冲则跳到下一段。

```cpp
// GA_MeleeAttack.cpp
if (bInComboWindow)
{
    if (!bComboInputBuffered) { /* 记录缓冲 */ }
    else { AdvanceCombo(); }
}
```

→ [`GA_MeleeAttack.cpp`](Source/GASCombat/Private/GameplayAbility/GA_MeleeAttack.cpp)、[`ComboDataAsset.h`](Source/GASCombat/Public/DataAsset/ComboDataAsset.h)

### 3. 近战命中判定

服务器从角色位置沿朝向做球形扫描，去重后逐个过滤：已死、无 ASC、无敌标签、同队伍；合法目标各应用一次伤害 GE，倍率通过 `SetByCaller` 传入。

```cpp
// GASMeleeAbilityBase.cpp
GetWorld()->SweepMultiByChannel(HitResults, Start, End,
    FQuat::Identity, ECC_Pawn, FCollisionShape::MakeSphere(TraceRadius), Params);
```

→ [`GASMeleeAbilityBase.cpp`](Source/GASCombat/Private/GameplayAbility/GASMeleeAbilityBase.cpp)

### 4. 吸附与防穿墙

`MotionWarping` 把根运动对齐到最近敌人；落点先做一次 `LineTrace`，命中墙体时压到墙前，再用点积校验落点在角色前方。

```cpp
if (GetWorld()->LineTraceSingleByChannel(Hit, AvatarLoc, Desired, ECC_Visibility, Params))
{
    Desired = Hit.ImpactPoint - Direction * MinGap;
}
WarpComp->AddOrUpdateWarpTargetFromLocationAndRotation(WarpTargetName, Desired, Rot);
```

### 5. 属性与派生

8 项属性通过 `DOREPLIFETIME_CONDITION_NOTIFY` 复制；`PreAttributeChange` 统一钳制；最大生命、攻击、护甲、暴击、回蓝等次要属性由 `MMC` 从主属性 + 等级计算。

```cpp
// GASAttributeSet.cpp
if (GetHealthAttribute() == Attribute)
{
    NewValue = FMath::Clamp(NewValue, 0.f, GetMaxHealth());
}
```

→ [`GASAttributeSet.cpp`](Source/GASCombat/Private/AbilitySystem/GASAttributeSet.cpp)、[`MMC/`](Source/GASCombat/Private/MMC)

### 6. 受击与死亡

受击：属性集委托 → 服务器算四方向（点积取主轴）→ `NetMulticast` 播蒙太奇，0.25s 冷却统一在服务器。
死亡：`bOutOfHealth` 锁存 + `bDead` 复制双保险；停能力、打 `State.Dead`、关碰撞、禁移动、广播 `OnDeath`；客户端 `OnRep_Dead` 补表现。

```cpp
// GASCharacterBase.cpp
bDead = true;
ASC->CancelAllAbilities();
ASC->AddReplicatedLooseGameplayTag(GASGameplayTags::State_Dead);
SetCanBeDamaged(false);
OnDeath.Broadcast(Killer);
```

→ [`GASCharacterBase.cpp`](Source/GASCombat/Private/Character/GASCharacterBase.cpp)、[`HitReactDataAsset.h`](Source/GASCombat/Public/DataAsset/HitReactDataAsset.h)

### 7. UI 解耦

`WidgetController` 订阅 ASC 的属性变化委托并广播给 Widget；属性面板条目由 `AttributeInfo` 配置生成，加属性只改配置。

→ [`GASOverlayWidgetController.cpp`](Source/GASCombat/Private/Widget/WidgetController/GASOverlayWidgetController.cpp)、[`MenuAttributeWidgetController.cpp`](Source/GASCombat/Private/Widget/WidgetController/MenuAttributeWidgetController.cpp)

---

## 操作说明

> 键位在 `Content/Blueprints/Input/IMC_GASContext` 中配置，若与下表不一致以资产为准。

| 动作 | 默认按键 |
|---|---|
| 移动 / 视角 | WASD / 鼠标 |
| 跳跃 | Space |
| 普攻（三段连招） | 鼠标左键 |
| 技能 | E / F / R |
| 闪避 | Shift |
| 切换武器形态 | 1 / 2 |

---

## 快速开始

### 环境要求

- Unreal Engine **5.4**
- Visual Studio 2022（含「使用 C++ 的游戏开发」工作负载）
- Windows 10/11

### 编译与运行

```bash
# 1. 克隆（含 LFS 资源）
git clone https://github.com/UG-U/GASCombat.git
cd GASCombat

# 2. 生成工程文件
#    Windows：右键 GASCombat.uproject → Generate Visual Studio project files

# 3. 用 VS 打开 GASCombat.sln，Development Editor / Win64 编译
#    或直接双击 GASCombat.uproject，让编辑器提示编译模块
```

打开 `Content/ThirdPerson/Maps/ThirdPersonMap`，点击 Play 运行。
需要更干净的画面时用 **Standalone Game** 模式运行。

### 关键资产

| 资产 | 路径 |
|---|---|
| 默认地图 | `Content/ThirdPerson/Maps/ThirdPersonMap` |
| 游戏模式 | `Content/Blueprints/GameMode/BP_GameMode` |
| 玩家角色 | `Content/Blueprints/Character/BP_GASCharacter` |
| 敌人 | `Content/Blueprints/Enemy/BP_EnemyBase` |
| HUD | `Content/Blueprints/UI/HUD/BP_GASHUD` |
| 输入映射 | `Content/Blueprints/Input/IMC_GASContext` |

---

## 项目结构

```text
GASCombat/
├─ Config/                      # 引擎与项目配置
├─ Content/
│  ├─ Blueprints/
│  │  ├─ Character/             # BP_GASCharacter / BP_BladerCharacter
│  │  ├─ Enemy/                 # BP_EnemyBase
│  │  ├─ GameMode/              # BP_GameMode
│  │  ├─ Input/                 # IMC_GASContext、InputAction
│  │  ├─ UI/                    # HUD、Widget、WidgetController 蓝图
│  │  └─ GameplayAbilitySystem/ # GE、技能、效果 Actor
│  └─ ThirdPerson/              # 地图与模板资源
├─ Docs/                        # 设计文档、数值设计、开发记录
├─ Source/GASCombat/
│  ├─ Public/
│  │  ├─ AbilitySystem/         # GASASC、GASAttributeSet
│  │  ├─ Character/             # GASCharacterBase / GASCharacter / GASEnemy
│  │  ├─ DataAsset/             # Combo / Skill / AttributeInfo / HitReact
│  │  ├─ GameplayAbility/       # GA_MeleeAttack、GASMeleeAbilityBase、E/F/R、闪避
│  │  ├─ MMC/                   # 属性派生计算
│  │  ├─ Widget/                # WidgetController
│  │  └─ ...
│  └─ Private/                  # 与 Public 一一对应
└─ GASCombat.uproject
```

---

## 设计取舍

- **为什么 ASC 放 PlayerState（玩家）**：跨 Pawn 重生保留能力与属性；敌人放 Character，复制模式用 Full，便于所有客户端看到血条和受击。
- **为什么用委托而不是轮询**：属性集是伤害结算的唯一收口，`PostGameplayEffectExecute` 广播后，受击 / 死亡 / UI 各自订阅，角色类不需要互相知道。
- **为什么受击方向在服务器算**：客户端各算一套会因时序不同导致表现不一致，且可被篡改；服务器算完只广播一个枚举，带宽 1 字节。
- **为什么死亡需要幂等锁存**：一次技能多段命中、同一帧多个 GE，都可能在血量归零后重复触发死亡；`bOutOfHealth` + `bDead` 双保险。
- **为什么用 Unreliable 多播**：受击是纯表现，丢包只少播一次动画，不影响逻辑。

---

## 已知问题与路线图

### 已知问题

- 敌人没有 AI，不会主动攻击，战斗压力靠手动布置。
- 玩家死亡后武器未隐藏（`AGASCharacter::Die` 未处理武器 Actor）。
- 受击只停动画、不打断正在运行的能力。
- F/R 技能与剑气伤害未完全接入。
- 多人仅实现复制架构，双端联调与延迟测试尚未完成。

### 路线图

- [ ] 敌人 AI（AIController + 行为树：巡逻 / 追击 / 攻击）
- [ ] 经验与等级闭环（`AGASPlayerState` 字段、击杀归属、升级重算）
- [ ] 伤害公式接入（护甲减伤、暴击、ExecutionCalculation）
- [ ] 受击打断与硬直配置
- [ ] 双人联机延迟测试与性能采样
- [ ] 打包与演示视频

---

## 第三方资源

`Content/AncientContent`、`Content/FXVarietyPack`、`Content/LevelPrototyping` 等目录来自第三方素材包 / 引擎示例内容，版权归原作者所有，**不在本项目 MIT 许可范围内**；商用或再分发前请自行确认授权。

---

## License

代码采用 [MIT License](LICENSE)。若仓库暂无 `LICENSE` 文件，可自行添加；第三方美术与音频资源除外。

---

## 联系

- GitHub：[@UG-U](https://github.com/UG-U)
- 项目仓库：https://github.com/UG-U/GASCombat
- 邮箱：2114992439@qq.com
