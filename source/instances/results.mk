#!/usr/bin/make -f

TARGETS = genrgens.2.eps genrgens.3.eps genrgens.5.eps genrgens.10.eps \
					icdfa.2.eps icdfa.3.eps icdfa.5.eps icdfa.10.eps
# TARGETS += icdfa.0A.3d.eps icdfa.0B.3d.eps icdfa.DM.3d.eps icdfa.IS.3d.eps icdfa.B3.3d.eps genrgens.10.rewrite.eps genrgens.DM.3d.eps

all: $(TARGETS)

clean:
	rm -f $(TARGETS) $(TARGETS:.eps=.tex) $(TARGETS:.eps=*.dat) 
	rm -f genrgens.*.3d.dat genrgens-no-rewrite.10.*.dat genrgens.10.rewrite.gp fit.log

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

genrgens.%.RA.n.col: genrgens.%.n.col
	cat /dev/null > $@
	for n in $$(<$<) ; do echo "scale=2 ; $$n - 2.5" | bc >> $@ ; done

genrgens.%.0A.n.col: genrgens.%.n.col
	cat /dev/null > $@
	for n in $$(<$<) ; do echo "scale=2 ; $$n - 1.5" | bc >> $@ ; done

genrgens.%.0B.n.col: genrgens.%.n.col
	cat /dev/null > $@
	for n in $$(<$<) ; do echo "scale=2 ; $$n - 0.5" | bc >> $@ ; done

genrgens.%.DM.n.col: genrgens.%.n.col
	cat /dev/null > $@
	for n in $$(<$<) ; do echo "scale=2 ; $$n + 0.5" | bc >> $@ ; done

genrgens.%.IS.n.col: genrgens.%.n.col
	cat /dev/null > $@
	for n in $$(<$<) ; do echo "scale=2 ; $$n + 1.5" | bc >> $@ ; done

genrgens.%.B3.n.col: genrgens.%.n.col
	cat /dev/null > $@
	for n in $$(<$<) ; do echo "scale=2 ; $$n + 2.5" | bc >> $@ ; done

%.RA.n.col: %.n.col
	cat /dev/null > $@
	for n in $$(<$<) ; do echo "scale=2 ; $$n - 1.25" | bc >> $@ ; done

%.0A.n.col: %.n.col
	cat /dev/null > $@
	for n in $$(<$<) ; do echo "scale=2 ; $$n - 0.75" | bc >> $@ ; done

%.0B.n.col: %.n.col
	cat /dev/null > $@
	for n in $$(<$<) ; do echo "scale=2 ; $$n - 0.25" | bc >> $@ ; done

%.DM.n.col: %.n.col
	cat /dev/null > $@
	for n in $$(<$<) ; do echo "scale=2 ; $$n + 0.25" | bc >> $@ ; done

%.IS.n.col: %.n.col
	cat /dev/null > $@
	for n in $$(<$<) ; do echo "scale=2 ; $$n + 0.75" | bc >> $@ ; done

%.B3.n.col: %.n.col
	cat /dev/null > $@
	for n in $$(<$<) ; do echo "scale=2 ; $$n + 1.25" | bc >> $@ ; done

%.RA.col %.0A.col %.0B.col %.DM.col %.IS.col %.B3.col: %.log
	for s in RA 0A 0B DM IS B3 ; do \
		grep "strategy=$$s" $< | sed 's/.* n=//' | sort -g | \
			sed -e 's/.* min=//' -e 's/ avg=/ /' -e 's/ max=/ /' > $*.$$s.col ; done

%.RA.3d.dat %.0A.3d.dat %.0B.3d.dat %.DM.3d.dat %.IS.3d.dat %.B3.3d.dat: %.log
	for s in RA 0A 0B DM IS B3 ; do \
		grep "strategy=$$s" $< | sed 's/.* n=//' | sort -g | \
		sed -e 's/ k=\([[:digit:]]\+\) .* avg=\([[:digit:]\.]\+\) .*$$/ \1 \2/' | \
		perl -n -e '/^(\d+) (\d+) (\d*\.\d+)$$/ or next; printf "%3d %3d %.3f\n", $$1, $$2, $$3;' | sort -g | \
		awk '$$1 != prev {printf "\n"; prev=$$1} ; {print}' > $*.$$s.3d.dat ; done

%.RA.max.dat %.0A.max.dat %.0B.max.dat %.DM.max.dat %.IS.max.dat %.B3.max.dat: %.log
	for s in RA 0A 0B DM IS B3 ; do \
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

genrgens.10.rewrite.gp: genrgens.10.0A.3d.dat genrgens.10.0B.3d.dat genrgens.10.DM.3d.dat genrgens.10.IS.3d.dat genrgens.10.B3.3d.dat \
											genrgens-no-rewrite.10.0A.3d.dat genrgens-no-rewrite.10.0B.3d.dat genrgens-no-rewrite.10.DM.3d.dat genrgens-no-rewrite.10.IS.3d.dat genrgens-no-rewrite.10.B3.3d.dat
	echo 'set terminal epslatex size 15cm,15cm' > $@
	echo 'set title "$$|\\\Sigma|=10$$"' >> $@
	echo "set output \"genrgens.10.rewrite.eps\"" >> $@
	echo 'set xlabel "terminal symbols in RE"' >> $@
	echo 'set ylabel "reduction of alphabetic width (averaged)"' >> $@
	echo 'set key left top reverse Left' >> $@
	echo 'set xrange [7:103]' >> $@
	# echo 'set yrange [0.9998:1.0042]' >> $@
	echo 'set key center top' >> $@
	printf 'plot' >> $@
	printf ' "< ( paste genrgens.10.0A.3d.dat genrgens-no-rewrite.10.0A.3d.dat | sed '/^[[:space:]]*$$/d' )" using 1:(($$6-$$3)*$$1) title "\\\\textbf{0A}" with linespoints pt 1,' >> $@
	printf ' "< ( paste genrgens.10.0B.3d.dat genrgens-no-rewrite.10.0B.3d.dat | sed '/^[[:space:]]*$$/d' )" using 1:(($$6-$$3)*$$1) title "\\\\textbf{0B}" with linespoints pt 2,' >> $@
	printf ' "< ( paste genrgens.10.DM.3d.dat genrgens-no-rewrite.10.DM.3d.dat | sed '/^[[:space:]]*$$/d' )" using 1:(($$6-$$3)*$$1) title "\\\\textbf{DM}" with linespoints pt 6,' >> $@
	printf ' "< ( paste genrgens.10.IS.3d.dat genrgens-no-rewrite.10.IS.3d.dat | sed '/^[[:space:]]*$$/d' )" using 1:(($$6-$$3)*$$1) title "\\\\textbf{IS}" with linespoints pt 4,' >> $@
	printf ' "< ( paste genrgens.10.B3.3d.dat genrgens-no-rewrite.10.B3.3d.dat | sed '/^[[:space:]]*$$/d' )" using 1:(($$6-$$3)*$$1) title "\\\\textbf{B3S}" with linespoints pt 5' >> $@
	echo  >> $@
	echo 'set output' >> $@

genrgens.%.gp: genrgens.%.B3.max.dat genrgens.%.RA.dat genrgens.%.0A.dat genrgens.%.0B.dat genrgens.%.DM.dat genrgens.%.IS.dat genrgens.%.B3.dat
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
	#echo "fit f(x) \"genrgens.$*.B3.max.dat\" using 1:3 via a,b" >> $@
	printf 'plot' >> $@
	printf ' "genrgens.$*.RA.dat" using 1:3:2:4 title "\\\\textbf{RA}" with yerrorbars,' >> $@
	printf ' "genrgens.$*.0A.dat" using 1:3:2:4 title "\\\\textbf{0A}" with yerrorbars,' >> $@
	printf ' "genrgens.$*.0B.dat" using 1:3:2:4 title "\\\\textbf{0B}" with yerrorbars,' >> $@
	printf ' "genrgens.$*.DM.dat" using 1:3:2:4 title "\\\\textbf{DM}" with yerrorbars,' >> $@
	printf ' "genrgens.$*.IS.dat" using 1:3:2:4 title "\\\\textbf{IS}" with yerrorbars,' >> $@
	printf ' "genrgens.$*.B3.dat" using 1:3:2:4 title "\\\\textbf{B3S}" with yerrorbars' >> $@
	#echo 'a + b * x title "A + Bx" with lines' >> $@
	echo >> $@
	echo 'set output' >> $@

genrgens.%.3d.gp: genrgens.%.3d.dat
	echo 'set terminal epslatex color size 15cm,15cm' > $@
	echo "set output \"genrgens.$*.3d.eps\"" >> $@
	echo 'set pm3d at b' >> $@
	echo 'set xlabel "terminal symbols in RE"' >> $@
	echo 'set ylabel "$$|\\\Sigma|$$"' >> $@
	echo 'set key left top reverse Left' >> $@
	echo 'set label 1 "Averaged alphabetic width" center rotate by 90 at graph 0, graph 0, graph 0.5 offset -5' >> $@
	echo 'splot "$<" using 1:2:($$3*$$1) title "\\\\textbf{$*}" with lines' >> $@
	echo 'set output' >> $@

%.3d.gp: %.3d.dat
	echo 'set terminal epslatex color size 15cm,15cm' > $@
	echo "set output \"$*.3d.eps\"" >> $@
	echo 'set pm3d at b' >> $@
	echo 'set xlabel "states"' >> $@
	echo 'set ylabel "$$|\\\Sigma|$$"' >> $@
	echo 'set key left top reverse Left' >> $@
	echo 'set label 1 "log(averaged alphabetic width)" center rotate by 90 at graph 0, graph 0, graph 0.5 offset -7' >> $@
	echo 'set logscale z' >> $@
	echo 'splot "$<" title "\\\\textbf{$(shell echo $* | sed 's/.*\.//')}" with lines' >> $@
	echo 'set output' >> $@

%.gp: %.B3.max.dat %.RA.dat %.0A.dat %.0B.dat %.DM.dat %.IS.dat %.B3.dat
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
	echo 'fit f(x) "$*.B3.max.dat" using 1:3:(1/exp($$1)) via a' >> $@
	printf 'plot' >> $@
	printf ' "$*.RA.dat" using 1:3:2:4 title "\\\\textbf{RA}" with yerrorbars,' >> $@
	printf ' "$*.0A.dat" using 1:3:2:4 title "\\\\textbf{0A}" with yerrorbars,' >> $@
	printf ' "$*.0B.dat" using 1:3:2:4 title "\\\\textbf{0B}" with yerrorbars,' >> $@
	printf ' "$*.DM.dat" using 1:3:2:4 title "\\\\textbf{DM}" with yerrorbars,' >> $@
	printf ' "$*.IS.dat" using 1:3:2:4 title "\\\\textbf{IS}" with yerrorbars,' >> $@
	printf ' "$*.B3.dat" using 1:3:2:4 title "\\\\textbf{B3S}" with yerrorbars,' >> $@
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

PREC = \
	genrgens.2.gp genrgens.2.0A.dat genrgens.2.0B.dat genrgens.2.DM.dat genrgens.2.IS.dat genrgens.2.B3.dat \
	genrgens.3.gp genrgens.3.0A.dat genrgens.3.0B.dat genrgens.3.DM.dat genrgens.3.IS.dat genrgens.3.B3.dat \
	genrgens.10.gp genrgens.10.0A.dat genrgens.10.0B.dat genrgens.10.DM.dat genrgens.10.IS.dat genrgens.10.B3.dat
# .PRECIOUS: $(PREC)


.PHONY: all

