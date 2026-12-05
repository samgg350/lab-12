# ESE 124 Exercise 12 - top-level Makefile
#   make         build every question (each folder has its own Makefile)
#   make test    run the autograder
#   make clean   clean every folder
# You can also build one question:   cd q1_islands   then   make

all:
	-$(MAKE) -C q1_islands
	-$(MAKE) -C q2_oranges
	-$(MAKE) -C q3_courses
	-$(MAKE) -C q4_brobank
	-$(MAKE) -C q5_ladder

test:
	python3 tests/run_all_tests.py

clean:
	-$(MAKE) -C q1_islands clean
	-$(MAKE) -C q2_oranges clean
	-$(MAKE) -C q3_courses clean
	-$(MAKE) -C q4_brobank clean
	-$(MAKE) -C q5_ladder clean
	rm -rf tests/.build tests/debug tests/last_report.txt

.PHONY: all test clean
