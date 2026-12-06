# 作业9：重写溢出中断服务程序

## 提交内容与运行环境

INTO9.C 是16位DOS C程序，使用Open Watcom扩展的内联汇编和中断函数。
INTO9.EXE 在DOSBox中运行。BUILD9.BAT用于在已配置的Open Watcom环境重新编译。
本机已将便携工具解压到 `C:\Users\GGLiu\Documents\ChatGPT\汇编语言\work\ow`，没有改系统PATH。
Windows PowerShell可在提交目录执行 `./BUILD9.ps1`，换机器时用 `-WatcomRoot` 指定工具目录。
这题的C程序本身就是实际DOS程序，不另做Windows版模拟中断。

程序测试8组16位有符号加法，其中3组溢出。ISR仅累计溢出次数，返回C后拒绝使用溢出结果并报告错误。正常结束前恢复原4号中断向量，并检查恢复结果。

## 核心实现

```c
__asm {
    mov ax,a
    add ax,b
    into
    mov wrapped,ax
}
```

ADD和INTO相邻，避免其他运算改写OF。不使用JO或JNO。INTO根据OF决定是否进入4号中断；它不是无条件的INT 4。
C中仅计算扩展到long的参考结果，用于测试核对；可能溢出的16位加法只在汇编中执行，不在普通C表达式中触发未定义行为。

## 中断向量与处理流程

实模式中断向量表位于0000:0000，每项4字节：前2字节IP，后2字节CS。
4号中断向量位于0000:0010，向量本身与它指向的处理程序地址是两个概念。

1. `_dos_getvect(4)`保存旧向量；
2. `_dos_setvect(4, overflow_handler)`安装新的处理程序；
3. OF=1时执行INTO，CPU压入FLAGS、CS、下一条指令IP，并清IF、TF；
4. 编译器生成的中断函数入口保存寄存器并建立数据段环境；
5. ISR修改volatile计数器；
6. 编译器恢复寄存器，用IRET恢复IP、CS、FLAGS；
7. C代码检测计数器变化并报告溢出；
8. 正常结束前恢复并核对原中断向量。

ISR内没有printf或DOS服务调用，避免DOS不可重入问题。ISR返回时必须使用IRET，而非普通RET。
恢复向量保证本程序正常退出后，不会留下指向已释放程序内存的中断入口。

## CF、OF与题图文字勘误

- CF反映无符号运算的进位/借位；OF反映有符号结果超出当前位宽。
- OF=1表示结果不适合按当前位宽解释为有符号数，不代表所有数值解释都错误。
- ADD置OF并不会自动调用4号中断，必须执行INTO才能按OF触发。
- 32767+1：16位结果8000H，OF=1、CF=0。
- -1+1：16位结果0000H，OF=0、CF=1，INTO不触发。
- 题图“C溢出是NB行为”应理解为UB（Undefined Behavior）：有符号整数溢出是未定义行为；无符号整数运算按模回绕。

## 除零与溢出的分层分析

| 层次 | 整数除零 | 整数加法溢出 |
| --- | --- | --- |
| x86硬件 | DIV/IDIV除数为0或商无法容纳触发0号除法异常；具体返回IP语义需区分8086和后续CPU | ADD设置OF；INTO在OF=1时触发4号中断 |
| DOS实模式 | 由向量0指向的ISR决定，不能简单返回并继续使用未定义商 | 可通过向量4安装本作业ISR |
| 现代操作系统 | 根据系统和运行时转成信号/异常，可能终止进程 | 普通ADD通常只改标志，不保证产生语言异常；x86-64长模式不支持INTO |
| C | 整数除零、有符号商无法表示均为UB | 有符号溢出为UB；无符号运算按模回绕 |
| Java | 整数除零抛ArithmeticException；最小值除-1回绕到最小值 | 普通int/long运算回绕；Math.addExact可检查 |
| Python | 整数除零抛ZeroDivisionError | int采用任意精度，通常不发生固定位宽整数溢出，但受可用内存限制 |

不能把语言异常、CPU异常和DOS中断向量混为一谈。该程序不故意执行除零，避免0号异常造成无法正常恢复向量。

## 测试步骤

DOSBox中进入本目录，输入 `INTO9.EXE`，程序自动测试，无需输入。

预期检查：

- 100+200=300；
- 32767+1和-32768+-1报告OVERFLOW；
- -100+50=-50；
- 32767+0、-32768+0正常；
- -1+1=0，虽然CF=1但不触发INTO；
- 20000+20000报告OVERFLOW；
- Overflow interrupts为3，Original INT 4 restored为YES，Self-test为PASS。

## DEBUG单步建议

用 `DEBUG INTO9.EXE`，根据反汇编定位ADD/INTO，先以正常值测试，再以32767+1测试。
ADD后使用R检查OF；T执行INTO后检查CS:IP跳入ISR，SP因硬件中断帧先减少6字节，随后因编译器保存寄存器继续减小。到IRET前，栈顶依次是返回IP、CS、FLAGS，IRET后恢复。
可用 `D 0000:0010 L 4` 对比安装前、安装后和恢复后的向量值。每次装入地址可能不同，不应硬编码截图里的0070:0008。
中断函数汇编入口和IRET证据见配套反汇编注释。

## 学习心得

内联汇编与C之间不仅要传递数值，还要维护标志和寄存器。OF必须在产生它的指令后立即检查；通过INTO把检测交给中断服务程序后，ISR需要恢复上下文并把错误通知主程序。拒绝使用溢出结果才是错误处理，单纯显示提示后继续把回绕值当成正确答案仍有问题。

## 本次实际验证记录

使用Open Watcom 16位编译器，参数 `-bt=dos -ms -0 -od -d2`，编译链接成功。
DOSBox 0.74实际运行8组测试，3组正确触发溢出中断，所有正常值正确。
程序打印 `Original INT 4 restored: YES` 和 `Self-test: PASS`。完整结果见测试输出.txt。
wdis对本次目标模块的反汇编确认：0050处ADD后0054处紧接CE(INTO)，ISR在002A处是CF(IRET)。
未进行交互式DEBUG单步截图；上述DEBUG章节为复现建议。
实际构建时曾遇到PowerShell将未引用的 `-fe=INTO9.EXE` 参数拆分，改成单独引用各参数后构建通过；BUILD9.ps1已经采用此写法。

## 参考资料

- Open Watcom中断函数与编译器扩展：https://open-watcom.github.io/open-watcom-v2-wikidocs/clr.html
- Open Watcom向量函数：https://open-watcom.github.io/open-watcom-v2-wikidocs/clib.html
- Intel指令文档入口：https://www.intel.com/content/www/us/en/developer/articles/technical/intel-sdm.html
- Intel INTO指令：https://intel.github.io/SDM/instruction/INTn-INTO-INT3-INT1.html
- C11公开草案（6.5、6.5.5）：https://www.open-std.org/JTC1/SC22/WG14/www/docs/n1570.pdf
- Java表达式：https://docs.oracle.com/javase/specs/jls/se11/html/jls-15.html
- Python数值类型：https://docs.python.org/3/library/stdtypes.html#numeric-types-int-float-complex
