// This is an xv6-riscv user program
// for testing the pageAccess() system call
//-------------------------------------------
#include "kernel/types.h"
#include "kernel/riscv.h"
#include "user/user.h" // prototype of pageAccess() system call should be defined here

int main()
{
	char *buf;
	unsigned int abits;
	printf("Page access test starting\n");

	buf = valloc(32 * PGSIZE); // use valloc the get page align address
	if (buf == 0)
	{
		printf("malloc failed\n");
		exit(1);
	}

	if (pageAccess(buf, 32, &abits) < 0) // pageAccess() is the system call
	{
		printf("pageAccess failed\n");
		vfree(buf);
		exit(1);
	}
	// abits should now be zero since there was no read or write in buf yet.

	// abits &= ~(1 << 0); // use this line if use normal malloc instead of valloc
	if (abits != 0)
	{
		printf("%d Incorrect access bits set, bits are 0x%x\n", __LINE__, abits);
	}

	// Read and write to several different pages here
	// Change the page numbers and the number of pages to thoroughly test the system call
	buf[PGSIZE * 1] += 1;
	buf[PGSIZE * 2] += 1;
	buf[PGSIZE * 30] += 1;

	// Let pageAccess check the pages accessed in buf
	if (pageAccess(buf, 32, &abits) < 0)
	{
		printf("pageAccess failed\n");
		vfree(buf);
		exit(1);
	}

	// abits &= ~(1 << 0); // use this line if use normal malloc instead of valloc

	if (abits != ((1 << 1) | (1 << 2) | (1 << 30)))
	{
		printf("%d Incorrect access bits set, bits are 0x%x\n", __LINE__, abits);
	}
	else
	{
		printf("pageAccess is working correctly\n");
	}
	vfree(buf);
	exit(0);
}
