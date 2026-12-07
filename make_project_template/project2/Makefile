
SUBDIRS = src lib

.PHONY: all clean $(SUBDIRS)

all: $(SUBDIRS)
	@echo "===========success main============"
	cp src/main .

$(SUBDIRS):
	$(MAKE) -C $@

src:lib # 显式声明子目录之间的依赖

clean:
	for dir in $(SUBDIRS); do \
		$(MAKE) -C $$dir clean; \
	done
	rm -f main
