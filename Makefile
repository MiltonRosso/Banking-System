bank: main.c user.c account.c hash.c
	gcc main.c user.c account.c hash.c -o bank

target: dependencies