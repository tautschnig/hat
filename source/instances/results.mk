#!/usr/bin/make -f

all: icdfa.1.eps genrgens.1.eps

clean:
	rm -f *.eps

%.1.log: %.log
	grep 'k=1' $< > $@

%.n.col: %.log
	cat $< | sed 's/^.* n=\([[:digit:]]\+\).*$$/\1/' | sort -ug > $@

%.0A.n.col: %.n.col
	cat /dev/null > $@
	for n in $$(<$<) ; do echo "scale=2 ; $$n - 0.3" | bc >> $@ ; done

%.0B.n.col: %.n.col
	cat /dev/null > $@
	for n in $$(<$<) ; do echo "scale=2 ; $$n - 0.15" | bc >> $@ ; done

%.DM.n.col: %.n.col
	cat /dev/null > $@
	for n in $$(<$<) ; do echo "scale=2 ; $$n - 0.0" | bc >> $@ ; done

%.IS.n.col: %.n.col
	cat /dev/null > $@
	for n in $$(<$<) ; do echo "scale=2 ; $$n + 0.15" | bc >> $@ ; done

%.B3.n.col: %.n.col
	cat /dev/null > $@
	for n in $$(<$<) ; do echo "scale=2 ; $$n + 0.3" | bc >> $@ ; done

%.0A.col %.0B.col %.DM.col %.IS.col %.B3.col: %.log
	for s in 0A 0B DM IS B3 ; do \
		grep "strategy=$$s" $< | sed 's/.* n=//' | sort -g | \
			sed -e 's/.* min=//' -e 's/ avg=/ /' -e 's/ max=/ /' > $*.$$s.col ; done

%.dat: %.n.col %.col
	paste $^ > $@
	rm -f $*.col

%.gp: %.0A.dat %.0B.dat %.DM.dat %.IS.dat %.B3.dat
	echo 'set terminal postscript eps size 15cm,15cm' > $@
	echo "set output \"$*.eps\"" >> $@
	echo 'set xlabel "states/symbols in RE"' >> $@
	echo 'set ylabel "log(alphabetic width)"' >> $@
	echo 'set xrange [9:101]' >> $@
	echo 'set logscale y' >> $@
	echo 'set key right bottom' >> $@
	printf 'plot' >> $@
	printf " \"$*.0A.dat\" using 1:3:2:4 title \"0A\" with yerrorbars," >> $@
	printf " \"$*.0B.dat\" using 1:3:2:4 title \"0B\" with yerrorbars," >> $@
	printf " \"$*.DM.dat\" using 1:3:2:4 title \"DM\" with yerrorbars," >> $@
	printf " \"$*.IS.dat\" using 1:3:2:4 title \"IS\" with yerrorbars," >> $@
	printf " \"$*.B3.dat\" using 1:3:2:4 title \"B3\" with yerrorbars" >> $@
	echo >> $@
	echo 'set output' >> $@

%.eps: %.gp
	gnuplot $<

.PHONY: all

