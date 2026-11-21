# 作业 7：多模块实现输出日历

## 1. 完成内容

在作业 6 的基础上，把程序按照逻辑功能拆为 4 个汇编模块和 1 个宏文件：

| 文件 | 功能 |
| --- | --- |
| `CALMAIN.ASM` | 数据定义、输入检查、主程序 |
| `CALCORE.ASM` | 日历标题、缩进和日期排版 |
| `CALDATE.ASM` | 闰年、月份天数、首日星期算法 |
| `CALIO.ASM` | 字符串、字符、整数输入输出 |
| `CALMAC.INC` | `PRINT_TEXT`、`PUT_CHAR` 宏 |

四个 `.ASM` 分别生成 `.OBJ`，最后由 LINK 合并为 `CALMOD.EXE`。

还提供了多文件 C 版：`calendar_main.c`、`calendar_date.c`、`calendar_print.c` 和 `calendar.h`。

## 2. 模块间符号连接

- 定义方使用 `PUBLIC` 导出过程或数据；
- 使用方通过 `EXTRN 名称:类型` 声明外部符号；
- 同名的 `DATA_SEG ... PUBLIC` 和 `CAL_CODE ... PUBLIC` 由链接器组合；
- `CALMAIN.ASM` 是唯一包含程序入口 `END START` 的模块，其他模块使用 `END`。

## 3. 宏机制

`CALMAC.INC` 中定义：

```asm
PRINT_TEXT MACRO TEXT_LABEL
    LEA DX,TEXT_LABEL
    CALL PRINT_STRING
ENDM

PUT_CHAR MACRO CHARACTER
    MOV DL,CHARACTER
    CALL PRINT_CHAR
ENDM
```

宏在汇编阶段进行文本展开，不是运行时过程。因此宏本身没有返回地址，也不会额外占用栈；展开后的 `CALL PRINT_STRING` 或 `CALL PRINT_CHAR` 才会真正执行过程调用。宏适合封装短小、频繁且固定的指令序列；过程更适合较长逻辑，可以避免重复机器码。

## 4. CALL 机器码实测对比

最终 `CALMOD.EXE` 中观察到：

| 情形 | 实际机器码示例 | CS | 栈变化 |
| --- | --- | --- | --- |
| 同文件、同段调用 | `E8 8F FF` | 不变 | 返回 IP 入栈，SP-2 |
| 不同文件、同一组合段 | `E8 D6 00` | 不变 | 返回 IP 入栈，SP-2 |
| 不同文件、不同代码段 | `9A 00 00 5A 00` | 改变 | 返回 CS、IP 入栈，SP-4 |

由此可见，是否跨源文件并不直接决定 CALL 的编码，真正决定因素是目标过程是否与调用者处于同一代码段：

- `E8 rel16`：近调用，3 字节，目标是相对下一条指令的位移；
- `9A ptr16:16`：远调用，5 字节，指令直接包含目标 IP 和 CS；
- `RET` 的机器码是 `C3`；
- `RETF` 的机器码是 `CB`；
- `RETF 4` 的机器码是 `CA 04 00`，返回后再清除 4 字节参数。

完整反汇编证据见 `CALMOD_调用机器码注释.txt`。

## 5. CS、IP、SP 的保存和恢复

### 近调用

`CALCORE.ASM` 与 `CALDATE.ASM` 虽然是不同文件，但二者的代码都放入 `CAL_CODE` 组合段。执行 `CALL CALC_FIRST_DAY` 时：

1. CS 不变；
2. 返回 IP 压栈，SP 减 2；
3. IP 加上指令中的相对位移，转到目标过程；
4. `RET` 从栈中恢复 IP，SP 加 2。

### 远调用

`CALMAIN.ASM` 的 `MAIN_CODE` 调用 `CALCORE.ASM` 的 `CAL_CODE`，必须使用远调用：

1. 返回 CS、IP 都被压栈，SP 共减 4；
2. 指令中的新 CS:IP 被装入寄存器；
3. `RETF` 依次恢复 IP、CS，SP 加 4；
4. `RETF 4` 还会清除年份和月份两个栈参数。

## 6. 参数传递

- 寄存器：`READ_NUMBER` 用 DX 接收提示字符串，AX 返回输入结果；日期过程使用 AX、BX。
- 数据段：多个模块通过 PUBLIC/EXTRN 共享 `YEAR_VALUE`、`FIRST_DAY` 等数据。
- 栈：主程序压入 year、month，远调用 `PRINT_CALENDAR`；由于远返回地址占 4 字节，过程建立 BP 栈帧后通过 `[BP+8]` 取年份、`[BP+6]` 取月份。

## 7. 编译链接

```text
MASM CALMAIN.ASM;
MASM CALCORE.ASM;
MASM CALDATE.ASM;
MASM CALIO.ASM;
LINK CALMAIN.OBJ+CALCORE.OBJ+CALDATE.OBJ+CALIO.OBJ,CALMOD.EXE;
CALMOD.EXE
```

所有源文件和 `CALMAC.INC` 应放在同一目录。

## 8. DEBUG 单步观察

```text
DEBUG CALMOD.EXE
U
R
T
```

建议分别找到以下两类指令：

- `9A .... ....`：用 `T` 执行后观察 CS 改变，IP 跳到新段，SP 减 4；
- `E8 ....`：执行后 CS 不变，IP 跳转，SP 减 2。

再在 `RET` 或 `RETF` 前后输入 `R`，确认 CS、IP、SP 恢复。使用 `D SS:SP` 可以查看栈顶的返回 IP、返回 CS 和过程参数。

## 9. 测试结果

- 4 个模块均为 `0 Warning Errors`、`0 Severe Errors`；
- `2026-11` 与题目示例一致；
- `1900-02` 为 28 天；
- `2000-02`、`2024-02` 为 29 天；
- `2099-12` 正常；
- 年份 1899、月份 13 会提示重新输入；
- 五组有效输入的汇编版与多文件 C 版输出逐字符一致。

## 10. 调试过程记录

多模块实现时最需要注意的是外部符号类型必须一致。如果定义为 `PROC FAR`，使用方也必须声明为 `EXTRN ...:FAR`；同一组合段中的跨文件过程则声明为 `NEAR`。另一处容易出错的是远过程的栈参数偏移：远 CALL 的返回地址包含 CS、IP 共 4 字节，因此不能继续使用近过程的 `[BP+4]`、`[BP+6]` 布局。

本次最终程序中，`PRINT_CALENDAR` 使用 `[BP+8]` 读取 year、`[BP+6]` 读取 month，并以 `RETF 4` 返回。实际运行、栈平衡和输出均正常。

## 11. 学习心得

多模块并不只是把一个文件机械拆开，而是明确模块接口：哪些符号导出、哪些符号导入、参数如何传递、调用属于近还是远。宏与过程的差别也更清晰：宏减少书写但会复制机器码，过程共享代码但需要 CALL/RET 和栈操作。实际机器码证明，跨文件不等于远调用；段的组织方式才决定是否需要同时保存和修改 CS、IP。
