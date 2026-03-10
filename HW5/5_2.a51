MAIN:
	MOV R2, 30H	
	MOV R3, 31H

	MOV R4, 32H
	MOV R5, 33H

	ACALL ADDNUM
	MOV P2, R7
	MOV P2, R6        

	ACALL SUBNUM
	MOV P3, R7
	MOV P3, R6

	SJMP MAIN

ADDNUM:                               
	CLR C
	MOV A, R2       
	ADD A, R4
	MOV R6, A
	MOV A, R3       
	ADDC A, R5
	MOV R7, A
	RET

SUBNUM:                         
	CLR C
	MOV A, R2        
	SUBB A, R4
	MOV R6, A
	MOV A, R3        
	SUBB A, R5
    MOV R7, A
	RET