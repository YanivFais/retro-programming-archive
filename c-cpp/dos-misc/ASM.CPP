void main()
{
  unsigned letter_b=42;
  asm {
//.386      ; 386 opcodes enabled
//code_seg  segment use16     ; Addressing mode set for 16bit mode
//          assume cs:code_seg,ds:data_seg,ss:stack_seg
//begin:    mov ax,data_seg
//          mov ds,ax    
	  mov eax,letter_b
          mov ebx,10000h
          mul ebx           ; EDX=DX=DL=42h
          add edx,20h
	  mov ah,2
	  int 21h           ; Write out a character
	  mov ax,4c00h
	  int 21h           ; Exit
code_seg  ends

data_seg  segment use16     ; Addressing mode set for 16bit mode
 letter_b dd 42h            ; Letter "B"
data_seg  ends

stack_seg segment use16 stack
	   dw 100h dup (?)
stack_seg ends
end       begin
}
}
/*STAM SEGMENT STACK
     DB 100H DUP (0)
STAM ENDS


PROG SEGMENT
    ASSUME CS:PROG,DS:PROG,SS:STAM
FIRST: MOV AX,PROG
       MOV DS,AX

       MOV EAX,255
       MOV DL,0

KTOV:  MOV AH,2
       INT 21H
       INC DL
       LOOP KTOV

       MOV AX,4C00H
       INT 21H

PROG ENDS
END FIRST*/