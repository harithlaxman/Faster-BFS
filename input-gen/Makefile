ifdef LONG
INTT = -DLONG
endif

ifdef EDGELONG
INTE = -DEDGELONG
endif

ifdef OPENMP
PCC = g++
PCFLAGS = -O3 -fopenmp -march=native -DOPENMP $(INTT) $(INTE) -I./utils
else
PCC = g++
PCFLAGS = -O3 $(INTT) $(INTE) -I./utils
endif

COMMON = graphIO.h utils.h transpose.h quickSort.h parseCommandLine.h parallel.h blockRadixSort.h
GENERATORS = rMatGraph gridGraph randLocalGraph adjToBinary

.PHONY: all clean
all: $(GENERATORS)

% : %.c
	$(PCC) $(PCFLAGS) -o $@ $<

clean:
	rm -f *.o $(GENERATORS)

cleansrc:
	make -s clean
	rm -f $(COMMON)