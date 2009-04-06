#!/usr/bin/make -f

TARGETS = genrgens.2.eps genrgens.3.eps genrgens.5.eps genrgens.10.eps \
					icdfa.2.eps icdfa.3.eps icdfa.5.eps icdfa.10.eps
# TARGETS += icdfa.0A.3d.eps icdfa.0B.3d.eps icdfa.DM.3d.eps icdfa.IS.3d.eps icdfa.B3.3d.eps genrgens.10.rewrite.eps genrgens.DM.3d.eps

all: $(TARGETS)

clean:
	rm -f $(TARGETS) $(TARGETS:.eps=.tex) $(TARGETS:.eps=*.dat) 
	rm -f genrgens.*.3d.dat fit.log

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

genrgens.%.DM.n.col: genrgens.%.n.col
	cat /dev/null > $@
	for n in $$(<$<) ; do echo "scale=2 ; $$n - 0.5" | bc >> $@ ; done

genrgens.%.IS.n.col: genrgens.%.n.col
	cat /dev/null > $@
	for n in $$(<$<) ; do echo "scale=2 ; $$n + 0.0" | bc >> $@ ; done

genrgens.%.I2.n.col: genrgens.%.n.col
	cat /dev/null > $@
	for n in $$(<$<) ; do echo "scale=2 ; $$n + 0.5" | bc >> $@ ; done

%.DM.n.col: %.n.col
	cat /dev/null > $@
	for n in $$(<$<) ; do echo "scale=2 ; $$n - 0.5" | bc >> $@ ; done

%.IS.n.col: %.n.col
	cat /dev/null > $@
	for n in $$(<$<) ; do echo "scale=2 ; $$n + 0.0" | bc >> $@ ; done

%.I2.n.col: %.n.col
	cat /dev/null > $@
	for n in $$(<$<) ; do echo "scale=2 ; $$n + 0.5" | bc >> $@ ; done

%.DM.col %.IS.col %.I2.col: %.log
	for s in DM IS I2 ; do \
		grep "strategy=$$s" $< | sed 's/.* n=//' | sort -g | \
			sed -e 's/.* min=//' -e 's/ avg=/ /' -e 's/ max=/ /' > $*.$$s.col ; done

%.DM.3d.dat %.IS.3d.dat %.B2.3d.dat: %.log
	for s in DM IS I2 ; do \
		grep "strategy=$$s" $< | sed 's/.* n=//' | sort -g | \
		sed -e 's/ k=\([[:digit:]]\+\) .* avg=\([[:digit:]\.]\+\) .*$$/ \1 \2/' | \
		perl -n -e '/^(\d+) (\d+) (\d*\.\d+)$$/ or next; printf "%3d %3d %.3f\n", $$1, $$2, $$3;' | sort -g | \
		awk '$$1 != prev {printf "\n"; prev=$$1} ; {print}' > $*.$$s.3d.dat ; done

%.DM.max.dat %.IS.max.dat %.I2.max.dat: %.log
	for s in DM IS I2 ; do \
		grep "strategy=$$s" $< | sed 's/.* n=//' | sort -g | \
		sed -e 's/ k=\([[:digit:]]\+\) .* max=\([[:digit:]\.]\+\)$$/ \1 \2/' | \
		perl -n -e '/^(\d+) (\d+) (\d*\.\d+)$$/ or next; printf "%3d %3d %.3f\n", $$1, $$2, $$3;' | sort -g | \
		awk '$$1 != prev {printf "\n"; prev=$$1} ; {print}' > $*.$$s.max.dat ; done

genrgens.%.dat: genrgens.%.n.col %.col
	paste $^ > $@
	rm -f genrgens.$*.col

%.dat: %.n.col %.col
	paste $^ > $@
	rm -f $*.col

genrgens.%.gp: genrgens.%.IS.max.dat genrgens.%.DM.dat genrgens.%.IS.dat genrgens.%.I2.dat
	echo 'set terminal epslatex size 18cm,15cm' > $@
	echo 'set title "$$|\\\Sigma|=$*$$"' >> $@
	echo "set output \"genrgens.$*.eps\"" >> $@
	echo 'set xlabel "terminal symbols in RE"' >> $@
	echo 'set ylabel "blowup of RE"' >> $@
	echo 'set xrange [5:105]' >> $@
	echo 'set yrange [0:40]' >> $@
	echo 'set key at graph 0.035, graph 0.98 left reverse Left' >> $@
	#echo 'f(x) = a + x * b' >> $@
	#echo 'a = 1.0; b = 2.0;' >> $@
	#echo "fit f(x) \"genrgens.$*.IS.max.dat\" using 1:3 via a,b" >> $@
	printf 'plot' >> $@
	printf ' "genrgens.$*.DM.dat" using 1:3:2:4 title "\\\\textbf{DM}" with yerrorbars,' >> $@
	printf ' "genrgens.$*.IS.dat" using 1:3:2:4 title "\\\\textbf{IS}" with yerrorbars,' >> $@
	printf ' "genrgens.$*.I2.dat" using 1:3:2:4 title "\\\\textbf{I2}" with yerrorbars' >> $@
	#echo 'a + b * x title "A + Bx" with lines' >> $@
	echo >> $@
	echo 'set output' >> $@

%.gp: %.IS.max.dat %.DM.dat %.IS.dat %.I2.dat
	echo 'set terminal epslatex size 18cm,15cm' > $@
	echo "set output \"$*.eps\"" >> $@
	echo 'set xlabel "states"' >> $@
	echo 'set ylabel "log(alphabetic width)"' >> $@
	echo 'set xrange [2:54]' >> $@
	echo 'set yrange [10:1e+20]' >> $@
	echo 'set logscale y' >> $@
	echo 'set key at graph 0.035, graph 0.98 left reverse Left' >> $@
	echo 'f(x) = a *  b**x' >> $@
	k=$(shell echo $* | sed 's/.*\.//') ; b=`echo "scale=4; e(l(4)*(2*$$k-2)/(2*$$k+1))" | bc -l` ; echo "a = 50; b = $$b;" >> $@
	echo 'fit f(x) "$*.IS.max.dat" using 1:3:(1/exp($$1)) via a' >> $@
	printf 'plot' >> $@
	printf ' "$*.DM.dat" using 1:3:2:4 title "\\\\textbf{DM}" with yerrorbars,' >> $@
	printf ' "$*.IS.dat" using 1:3:2:4 title "\\\\textbf{IS}" with yerrorbars,' >> $@
	printf ' "$*.I2.dat" using 1:3:2:4 title "\\\\textbf{I2}" with yerrorbars,' >> $@
	echo 'a * b**x title "A * B**X" with lines' >> $@
	echo 'set output' >> $@

%.eps: %.gp
	rm -f fit.log
	gnuplot $<
	sed -i 's/includegraphics{$*}/includegraphics{fig\/$@}/' $*.tex
	if [ -e fit.log ] ; then \
		fita=`egrep "^a[[:space:]]+=" fit.log | tail -1 | awk '{ print $$3 }'` ; \
		fitb=`egrep "^b[[:space:]]+=" fit.log | tail -1 | awk '{ print $$3 }'` ; \
		if [ -z "$$fitb" ] ; then \
			k=$(shell echo $* | sed 's/.*\.//') ; fitb=`echo "scale=4; e(l(4)*(2*$$k-2)/(2*$$k+1))" | bc -l` ; \
		fi ; \
		sed -i "s/A + Bx/\$$$$fita + $$fitb n\$$/" $*.tex ; \
		sed -i "s/A \* B\*\*X/\$$$$fitb^n \\\cdot $$fita\$$/" $*.tex ; fi

.PHONY: all

