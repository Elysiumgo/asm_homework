; Shared macros.  They are expanded by MASM in every module that includes them.
PRINT_TEXT MACRO TEXT_LABEL
    LEA DX,TEXT_LABEL
    CALL PRINT_STRING
ENDM

PUT_CHAR MACRO CHARACTER
    MOV DL,CHARACTER
    CALL PRINT_CHAR
ENDM
