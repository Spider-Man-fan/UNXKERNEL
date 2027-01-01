/*
 * fiwix/mm/swapper.c
 *
 * Copyright 2018-2022, Jordi Sanfeliu. All rights reserved.
 * Distributed under the terms of the Fiwix License.
 */
/stdio.h>

/* kswapd continues the kernel initialization */
int kswapd(void)
{
	STI();

#ifdef CONFIG_SYSVIPC
	ipc_init();
#endif /* CONFIG_SYSVIPC */

	/* char devices */
	memdev_init();
	serial_init();
	lp_init();
#ifdef CONFIG_UNIX98_PTYS
	pty_init();
#endif /* CONFIG_UNIX98_PTYS */

	/* network */
#ifdef CONFIG_NET
	net_init();
	netdevice_init();
#endif /* CONFIG_NET */

	/* block devices */
	ramdisk_init();
	floppy_init();
	ata_init();

	/* starting system */
	mm_stats();
	fs_init();
	mount_root();
	init_init();

	/* make sure interrupts are enabled after initializing devices */
	STI();

	for(;;) {
		sleep(&kswapd, PROC_INTERRUPTIBLE);
		reclaim_inodes(reclaim_buffers());
		wakeup(&get_free_page);
	}
}
