	.name "Abel"
	.comment "L'amer noir."

	ld %0, r3

hi:	live %234
	ld %0, r3
	zjmp %:hi
