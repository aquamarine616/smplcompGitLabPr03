all: mySimpleComputer myTerm console

mySimpleComputer:
	$(MAKE) -C mySimpleComputer

myTerm:
	$(MAKE) -C myTerm

console: mySimpleComputer myTerm
	$(MAKE) -C console

run: all
	./console/pr01

clean:
	$(MAKE) -C mySimpleComputer clean
	$(MAKE) -C myTerm clean
	$(MAKE) -C console clean

.PHONY: all mySimpleComputer myTerm console run clean