all: run

run: disk.img
	qemu-system-x86_64 -m 64 -hda $< -hdb hdd.img -rtc base=localtime -M pc \
		-serial tcp::4444,server,nowait -smp 16,sockets=16,cores=1,threads=1

disk.img: 00.bootloader/bootloader.bin 01.kernel32/kernel32.bin 02.kernel64/kernel64.bin
	cat $^ > $@

00.bootloader/bootloader.bin: 01.kernel32/kernel32.bin 02.kernel64/kernel64.bin
	make -C 00.bootloader

01.kernel32/kernel32.bin:
	make -C 01.kernel32

02.kernel64/kernel64.bin:
	make -C 02.kernel64

clean:
	rm -f disk.img
	make -C 00.bootloader clean
	make -C 01.kernel32 clean
	make -C 02.kernel64 clean