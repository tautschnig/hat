#!/usr/bin/make -f

all: $(shell for i in `seq 1 10` ; do echo genrgens.$$i.eps ; done)

clean:
	rm -f *.eps

%.1.log: %.log
	grep 'k=1' $< > $@

%.2.log: %.log
	grep 'k=2' $< > $@

%.3.log: %.log
	grep 'k=3' $< > $@

%.4.log: %.log
	grep 'k=4' $< > $@

%.5.log: %.log
	grep 'k=5' $< > $@

%.6.log: %.log
	grep 'k=6' $< > $@

%.7.log: %.log
	grep 'k=7' $< > $@

%.8.log: %.log
	grep 'k=8' $< > $@

%.9.log: %.log
	grep 'k=9' $< > $@

%.10.log: %.log
	grep 'k=10' $< > $@

%.n.col: %.log
	cat $< | sed 's/^.* n=\([[:digit:]]\+\).*$$/\1/' | sort -ug > $@

%.0A.n.col: %.n.col
	cat /dev/null > $@
	for n in $$(<$<) ; do echo "scale=2 ; $$n - 2" | bc >> $@ ; done

%.0B.n.col: %.n.col
	cat /dev/null > $@
	for n in $$(<$<) ; do echo "scale=2 ; $$n - 1" | bc >> $@ ; done

%.DM.n.col: %.n.col
	cat /dev/null > $@
	for n in $$(<$<) ; do echo "scale=2 ; $$n - 0.0" | bc >> $@ ; done

%.IS.n.col: %.n.col
	cat /dev/null > $@
	for n in $$(<$<) ; do echo "scale=2 ; $$n + 1" | bc >> $@ ; done

%.B3.n.col: %.n.col
	cat /dev/null > $@
	for n in $$(<$<) ; do echo "scale=2 ; $$n + 2" | bc >> $@ ; done

%.0A.col %.0B.col %.DM.col %.IS.col %.B3.col: %.log
	for s in 0A 0B DM IS B3 ; do \
		grep "strategy=$$s" $< | sed 's/.* n=//' | sort -g | \
			sed -e 's/.* min=//' -e 's/ avg=/ /' -e 's/ max=/ /' > $*.$$s.col ; done

%.dat: %.n.col %.col
	paste $^ > $@
	rm -f $*.col

genrgens.%.gp: genrgens.%.0A.dat genrgens.%.0B.dat genrgens.%.DM.dat genrgens.%.IS.dat genrgens.%.B3.dat
	echo 'set terminal postscript eps size 15cm,15cm' > $@
	echo "set output \"genrgens.$*.eps\"" >> $@
	echo 'set xlabel "terminal symbols in RE"' >> $@
	echo 'set ylabel "blowup of RE"' >> $@
	echo 'set xrange [7:103]' >> $@
	echo 'set key right bottom' >> $@
	echo 'f(x) = a + x * b' >> $@
	echo 'a = 1.0; b = 2.0;' >> $@
	echo "fit f(x) \"genrgens.$*.0A.dat\" using 1:3 via a,b" >> $@
	printf 'plot' >> $@
	printf " \"genrgens.$*.0A.dat\" using 1:3:2:4 title \"0A\" with yerrorbars," >> $@
	printf " \"genrgens.$*.0B.dat\" using 1:3:2:4 title \"0B\" with yerrorbars," >> $@
	printf " \"genrgens.$*.DM.dat\" using 1:3:2:4 title \"DM\" with yerrorbars," >> $@
	printf " \"genrgens.$*.IS.dat\" using 1:3:2:4 title \"IS\" with yerrorbars," >> $@
	printf " \"genrgens.$*.B3.dat\" using 1:3:2:4 title \"B3\" with yerrorbars," >> $@
	echo 'a + x * b with lines' >> $@
	echo 'set output' >> $@

%.gp: %.0A.dat %.0B.dat %.DM.dat %.IS.dat %.B3.dat
	echo 'set terminal postscript eps size 15cm,15cm' > $@
	echo "set output \"$*.eps\"" >> $@
	echo 'set xlabel "states"' >> $@
	echo 'set ylabel "log(alphabetic width)"' >> $@
	echo 'set xrange [7:103]' >> $@
	echo 'set logscale y' >> $@
	echo 'set key right bottom' >> $@
	echo 'f(x) = a + x * b' >> $@
	echo 'a = 1.0; b = 2.0;' >> $@
	echo "fit f(x) \"$*.0A.dat\" using 1:3 via a,b" >> $@
	printf 'plot' >> $@
	printf " \"$*.0A.dat\" using 1:3:2:4 title \"0A\" with yerrorbars," >> $@
	printf " \"$*.0B.dat\" using 1:3:2:4 title \"0B\" with yerrorbars," >> $@
	printf " \"$*.DM.dat\" using 1:3:2:4 title \"DM\" with yerrorbars," >> $@
	printf " \"$*.IS.dat\" using 1:3:2:4 title \"IS\" with yerrorbars," >> $@
	printf " \"$*.B3.dat\" using 1:3:2:4 title \"B3\" with yerrorbars," >> $@
	echo 'a + x * b with lines' >> $@
	echo 'set output' >> $@

%.eps: %.gp
	gnuplot $<

.PHONY: all

