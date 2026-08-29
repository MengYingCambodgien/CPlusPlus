target = automate_km
dependency = 

CXX = g++ -std=c++26

create: $(target).cpp $(addsuffix .cpp, $(dependency))
	@$(CXX) $^ -o executable_files/$(basename $<).exe && cd executable_files && $(basename $<).exe && cd ..

commit: $(target).cpp $(addsuffix .cpp, $(dependency)) $(addsuffix .h, $(dependency))
	git add $^ Makefile && git commit -m "update"

commit_all:
	git add --all && git commit -m "update"

.PHONY: clean
clean: 
	$(if $(wildcard *.exe), del /F /Q *.exe)
