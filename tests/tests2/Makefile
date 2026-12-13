TOP = ../..
include $(TOP)/Makefile
SRC = $(TOPSRC)/tests/tests2
VPATH = $(SRC)

TESTS = $(patsubst %.c,%.test,\
    $(sort $(notdir $(wildcard $(SRC)/??_*.c)))\
    $(sort $(notdir $(wildcard $(SRC)/???_*.c))))

# some tests do not pass on all platforms, remove them for now
SKIP = 34_array_assignment.test # array assignment is not in C standard
ifeq (-$(CONFIG_arm_eabi)-$(CONFIG_arm_vfp)-,-yes--)
 SKIP += 22_floating_point.test
endif
ifeq (,$(filter i386,$(ARCH)))
 SKIP += 98_al_ax_extend.test 99_fastcall.test
endif
ifeq (,$(filter i386 x86_64,$(ARCH)))
 SKIP += 85_asm-outside-function.test # x86 asm
 SKIP += 127_asm_goto.test    # hardcodes x86 asm
endif
ifeq ($(CONFIG_backtrace),no)
 SKIP += 113_btdll.test
 CONFIG_bcheck = no
# no bcheck without backtrace
endif
ifeq ($(CONFIG_bcheck),no)
 SKIP += 112_backtrace.test
 SKIP += 114_bound_signal.test
 SKIP += 115_bound_setjmp.test
 SKIP += 116_bound_setjmp2.test
 SKIP += 117_builtins.test
 SKIP += 126_bound_global.test
 SKIP += 132_bound_test.test
endif
ifeq ($(CONFIG_dll),no)
 SKIP += 113_btdll.test # no shared lib support yet
 SKIP += 147_tls_shared.test
 SKIP += 148_linker_symbols.test
endif
ifneq (-$(ARCH)-,-x86_64-)
 SKIP += 147_tls_shared.test # initial-exec TLS only implemented on x86_64
endif
ifeq (-$(findstring gcc,$(CC))-,--)
 SKIP += $(patsubst %.expect,%.test,$(GEN-ALWAYS))
 SKIP += 159_eh_frame_dwarf.test
 SKIP += 160_r_eh_frame.test
endif
ifneq (-$(ARCH)-,-x86_64-)
 SKIP += 159_eh_frame_dwarf.test
 SKIP += 160_r_eh_frame.test
endif
ifneq (-$(TARGETOS)-,-Linux-)
 SKIP += 159_eh_frame_dwarf.test
 SKIP += 160_r_eh_frame.test
endif
ifeq ($(shell command -v readelf),)
 SKIP += 159_eh_frame_dwarf.test
endif
ifeq ($(shell command -v nm),)
 SKIP += 159_eh_frame_dwarf.test
endif
ifeq (-$(CONFIG_WIN32)-$(CONFIG_i386)$(CONFIG_arm)-,--yes-)
 SKIP += 95_bitfields%.test # type_align is different on 32bit-non-windows
endif
ifeq (-$(CONFIG_WIN32)-,-yes-)
 SKIP += 106_versym.test # No pthread support
 SKIP += 114_bound_signal.test # No pthread support
 SKIP += 117_builtins.test # win32 port doesn't define __builtins
 SKIP += 147_tls_shared.test # no ELF shared library TLS
 SKIP += 148_linker_symbols.test # ELF linker tests
endif
ifneq (,$(filter OpenBSD FreeBSD NetBSD DragonFly,$(TARGETOS)))
 SKIP += 106_versym.test # no pthread_condattr_setpshared
 SKIP += 114_bound_signal.test # libc problem signal/fork
 SKIP += 116_bound_setjmp2.test # No TLS_FUNC/TLS_VAR in bcheck.c
 SKIP += 144_tls.test 146_tls_extern.test 147_tls_shared.test # No tls support
endif
ifeq ($(CONFIG_OSX),yes)
 SKIP += 144_tls.test 146_tls_extern.test 147_tls_shared.test # TLS runtime not supported on Mach-O
 SKIP += 148_linker_symbols.test # ELF linker tests
endif
ifeq ($(CONFIG_pie),yes)
 SKIP += 148_linker_symbols.test # PIE executables do not use copy relocations
endif
ifeq (-$(ARCH)-,-arm-)
 SKIP += 144_tls.test 146_tls_extern.test # doesn't work currently
endif
ifneq (-$(ARCH)-,-arm64-)
 SKIP += 138_arm64_encoding.test
 SKIP += 139_arm64_errors.test
 SKIP += 140_arm64_extasm.test
endif
ifneq (-$(ARCH)-,-riscv64-)
 SKIP += 141_riscv_asm.test # riscv64 asm
endif
ifneq (-$(ARCH)-$(CONFIG_WIN32)-,-arm64-yes-)
 SKIP += 145_winarm64_interlocked.test
endif

# Some tests might need arguments
ARGS =
31_args.test : ARGS = arg1 arg2 arg3 arg4 arg5
46_grep.test : ARGS = '[^* ]*[:a:d: ]+\:\*-/: $$' $(SRC)/46_grep.c

# And some tests don't test the right thing with -run
NORUN =
42_function_pointer.test : NORUN = true
# riscv64 asm tests validate encoding, raw regs may crash at runtime

# Some tests might need different flags
FLAGS =
76_dollars_in_identifiers.test : FLAGS += -fdollars-in-identifiers
ifneq (-$(CONFIG_WIN32)-,-yes-)
22_floating_point.test: FLAGS += -lm
24_math_library.test: FLAGS += -lm
endif

# These tests run several snippets from the same file one by one
60_errors_and_warnings.test : FLAGS += -dt
96_nodata_wanted.test : FLAGS += -dt
139_arm64_errors.test : FLAGS += -dt
158_const_member_assignment.test : FLAGS += -dt
156_typeof_unqual.test : FLAGS += -Wall -Werror
156_typeof_unqual.test : GEN = $(GEN-TCC)

GEN-ALWAYS =
# GEN-ALWAYS += 95_bitfields.expect # does not work

# using the ms compiler for the really ms-compatible bitfields
95_bitfields_ms.test : GEN = $(GEN-MSC)

# this test compiles/links two files:
104_inline.test : FLAGS += $(subst 104,104+,$1)
104_inline.test : GEN = $(GEN-TCC)

# this test needs two files, and we want to invoke the linker
120_alias.test : FLAGS += $(subst 120,120+,$1)
120_alias.test : GEN = $(GEN-TCC)
120_alias.test : NORUN = true

# this test needs pthread
106_versym.test: FLAGS += -pthread
106_versym.test: NORUN = true

# constructor/destructor
108_constructor.test: NORUN = true

112_backtrace.test: FLAGS += -dt -b
112_backtrace.test 113_btdll.test 126_bound_global.test: FILTER += \
    -e 's;[0-9A-Fa-fx]\{5,\};........;g' \
    -e 's;0x[0-9A-Fa-f]\{1,\};0x?;g'

# this test creates two DLLs and an EXE
113_btdll.test: T1 = \
    $(TCC) -bt $1 -shared -D DLL=1 -o a1$(DLLSUF) && \
    $(TCC) -bt $1 -shared -D DLL=2 -o a2$(DLLSUF) && \
    $(TCC) -bt $1 a1$(DLLSUF) a2$(DLLSUF) -Wl,-rpath=. -o $*.exe && \
    ./$*.exe

114_bound_signal.test: FLAGS += -b
114_bound_signal.test: NORUN = true # tcc -run does not support fork and -b and SELINUX
115_bound_setjmp.test: FLAGS += -b
116_bound_setjmp2.test: FLAGS += -b
117_builtins.test: T1 = ( $(TCC) -run $1 && $(TCC) -b -run $1 )
ifneq ($(CONFIG_bcheck),no)
121_struct_return.test: FLAGS += -b
122_vla_reuse.test: FLAGS += -b
endif
125_atomic_misc.test: FLAGS += -dt
124_atomic_counter.test: FLAGS += -pthread
126_bound_global.test: FLAGS += -b
126_bound_global.test: NORUN = true
128_run_atexit.test: FLAGS += -dt
132_bound_test.test: FLAGS += -b
140_arm64_extasm.test: GEN = $(GEN-TCC)
141_riscv_asm.test: GEN = $(GEN-TCC)

# TLS needs executable and pthread, not -run
144_tls.test: FLAGS += -pthread
144_tls.test: NORUN = true

# Verify that undefined TLS symbols in TCC objects work with the system linker.
# (note: '$*' is '146_tls_extern' here)
146_tls_extern.test: T1 = \
	$(TCC) -c $1 -o $*-main.o && \
	$(TCC) -c $1 -DDEFS -o $*-defs.o && \
	$(CC) -no-pie -Wl,-z,noexecstack $*-main.o $*-defs.o -o $*.exe && \
	./$*.exe
ifeq (-$(CONFIG_WIN32)-,-yes-)
146_tls_extern.test : CC=$(TCC)
endif

# Check TLS access from a TCC linked executable to a shared library.
147_tls_shared.test: T1 = \
	$(TCC) -c $1 -o $*-main.o && \
	$(TCC) -DDEFS -shared -fPIC $1 -o $*-defs.so && \
	$(TCC) -no-pie -Wl,-rpath=. -o $*.exe $*-main.o $*-defs.so && \
	./$*.exe

# Check ELF linker symbols
148_linker_symbols.test: T1 = \
	for T in 1 2 3 4 5 6; do \
	  echo; echo "--- TEST $$T ---"; F=$*-$$T; \
	  $(TCC) $1 -DTEST=$$T+100 -c -fcommon -o $$F.o && \
	  $(TCC) $1 -DTEST=$$T+200 -shared -o $$F.so -fPIC && \
	  $(TCC) $1 -DTEST=$$T -Wl,-rpath=. -o $$F.exe $$F.o $$F.so -no-pie && \
	  ./$$F.exe; \
	done
148_linker_symbols.test: GEN=$(T1)

# Link a TCC object with multiple functions using the system linker, and
# check that the DWARF low_pc values are different (RELA addends).
159_eh_frame_dwarf.test: T1 = \
	$(TCC) -gdwarf -c $1 -o $*.o && \
	$(CC) -no-pie $*.o -o $*.exe && \
	./$*.exe && \
	f=$$(nm $*.exe | awk '$$2=="T" && $$3=="f"{print $$1; exit}' | sed 's/^0*//') && \
	g=$$(nm $*.exe | awk '$$2=="T" && $$3=="g"{print $$1; exit}' | sed 's/^0*//') && \
	low=$$(readelf --debug-dump=info $*.exe | sed -n 's/.*DW_AT_low_pc *: *0x//p' | sed 's/^0*//' | sort -u) && \
	echo "$$low" | grep -qx "$$f" && \
	echo "$$low" | grep -qx "$$g" && \
	echo OK

# Build a relocatable object from two translation units and link it with
# the system linker.  There must be only one .eh_frame terminator.
160_r_eh_frame.test: T1 = \
	$(TCC) -r $1 $(SRC)/r_eh_frame_2.c -o $*.o && \
	$(CC) -no-pie $*.o -o $*.exe && \
	./$*.exe

# Filter source directory in warnings/errors (out-of-tree builds)
FILTER = 2>&1 | sed -e 's,$(SRC)/,,g'

all test tests2.all: $(filter-out $(SKIP),$(TESTS))
	@$(MAKE) clean --no-print-directory -s

%.test: %.c %.expect
	@echo Test: $*...
	@$(call T1,$<) $(T3)

T1 = $(TCC) $(FLAGS) $(T2) $(ARGS)
T2 = $(if $(NORUN),$1 -o $*.exe && ./$*.exe,-run $1)
T3 = $(FILTER) >$*.output 2>&1 || true \
     && diff -Nbu $(filter %.expect,$^) $*.output \
     && rm -f $*.output $(filter $*.expect,$(GEN-ALWAYS))

# run single test and update .expect file, e.g. "make tests2.37+"
tests2.%+:
	@$(MAKE) $(call F2,$(call F1,$*)) --no-print-directory

# just run tcc to see the output, e.g. "make tests2.37-"
tests2.%-:
	@$(MAKE) $(call F1,$*) T3= --no-print-directory

# run single test, e.g. "make tests2.37"
tests2.%:
	@$(MAKE) $(call F1,$*) --no-print-directory

F1 = $(or $(filter $1_%,$(TESTS)),$1_???.test)
F2 = $1 UPDATE="$(patsubst %.test,%.expect,$1)"

# automatically generate .expect files with gcc:
%.expect :
	@echo Generating: $@
	@$(call GEN,$(SRC)/$*.c) $(FILTER) >$@ 2>&1
	@rm -f *.exe *.obj *.pdb

# using TCC for .expect if -dt in FLAGS
GEN = $(if $(filter -dt -bt -b,$(FLAGS)),$(GEN-TCC),$(GEN-CC))
GEN-CC = $(CC) -w -std=gnu99 $(FLAGS) $1 -o $*.exe && ./$*.exe $(ARGS)
GEN-TCC = $(T1)
GEN-MSC = $(MS-CC) $1 && ./$*.exe
MS-CC = cl

# tell make not to delete
.PRECIOUS: %.expect

# force .expect generation for these files
$(sort $(GEN-ALWAYS) $(UPDATE)) : force
force:

clean :
	rm -f fred.txt *.output *.o *.a *.exe *.dll *.so *.def $(GEN-ALWAYS)
