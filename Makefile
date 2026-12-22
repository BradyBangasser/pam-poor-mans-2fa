OUT:=out
SRC:=.
SO:=tpr.so
IP:=/lib64/security
EXE:=tprc
EIP:=/usr/local/bin

EP:=/usr/local/etc/tpr

all: out $(SO) public.pem $(EXE)

clean:
	rm -rf out $(SO) *.pem

install: $(EP) all
	sudo cp $(SO) /tmp/pam_$(SO)
	sudo chmod 644 /tmp/pam_$(SO)
	sudo chown root:root /tmp/pam_$(SO)
	sudo cp $(EXE) $(EIP)/$(EXE)
	sudo chmod 600 $(EIP)/$(EXE)
	sudo chown root:root $(EIP)/$(EXE)
	sudo chown root:root private.pem
	sudo chmod 400 private.pem
	sudo mv private.pem $(EP)/private.pem
	sudo chown root:root public.pem
	sudo chmod 444 public.pem
	sudo mv public.pem $(EP)/public.pem
	sudo mv /tmp/pam_$(SO) $(IP)/pam_$(SO)

uninstall:
	sudo rm -rf $(IP)/pam_$(SO) $(EIP)/$(EXE) $(EP)

$(EP):
	sudo mkdir -p $(EP)

private.pem:
	openssl ecparam -name prime256v1 -genkey -noout -out private.ec.key
	openssl pkcs8 -topk8 -in private.ec.key -out $@
	rm private.ec.key

public.pem: private.pem
	openssl ec -in $^ -pubout -out $@

out:
	mkdir -p $(OUT)

$(SO): $(OUT)/pam_tpr.c.o
	$(CC) -shared -fPIC -o $@ $^

$(EXE): $(OUT)/tprc.c.o
	$(CC) -o $@ $^ -lssl -lcrypto

$(OUT)/%.c.o: $(SRC)/%.c
	$(CC) -c -fPIC $^ -o $@

.PHONY: all clean uninstall install
