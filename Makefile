CC?=gcc
CFLAGS=-Wall -Werror -Wextra
JC:=javac

ifdef DEBUG
	CFLAGS+=-g
endif

OUT:=./out

JLOX:=./jlox
JLOXSRCS:=$(wildcard $(JLOX)/*.java)
JLOXCLASSES:=$(patsubst $(JLOX)/%.java,$(OUT)/%.class,$(JLOXSRCS))

CLOX:=./clox
CLOXSRCS:=$(wildcard $(CLOX)/*.c)
CLOXOUT:=$(OUT)/clox

default:
	@echo "Builds source outputs."
	@echo
	@echo "Recipes are:"
	@echo "- default   shows this message"
	@echo "- jlox      builds 'jlox' output into '$(OUT)' directory"
	@echo "- clox      builds 'clox' output into '$(CLOXOUT)' executable"
	@echo "- clean     clears the generated outputs"

$(OUT):
	mkdir $@

$(CLOXOUT): $(OUT)
	$(CC) $(CFLAGS) $(CLOXSRCS) -o $@

$(JLOXCLASSES): $(JLOXSRCS)
	$(JC) $^ -d $(OUT)

jlox: $(JLOXCLASSES)

clox: $(CLOXOUT)

clean:
	rm -rf $(OUT)

.PHONY: clean clox default jlox
