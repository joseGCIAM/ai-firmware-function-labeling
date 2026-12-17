//Create functions at start addresses found by an independent scan
//@category RE
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;

public class CreateMissingFuncs extends GhidraScript {
    @Override
    public void run() throws Exception {
        long[] starts = { 0x169L, 0x1dbL, 0x277L, 0xbc7L, 0x1adaL, 0x2176L, 0x21f0L, 0x2298L, 0x2371L, 0x2464L, 0x2484L, 0x2527L, 0x2741L, 0x27cfL, 0x27f4L, 0x2867L, 0x2888L, 0x28c1L, 0x291eL, 0x29d2L, 0x2b24L, 0x2b84L, 0x2bd7L, 0x3164L, 0x31f7L, 0x3249L, 0x3294L, 0x32a7L, 0x32aeL, 0x32b5L, 0x3a32L, 0x3b20L, 0x3b69L, 0x3b77L };
        int made = 0;
        for (int i = 0; i < starts.length; i++) {
            Address a = toAddr(starts[i]);
            if (getFunctionAt(a) != null) {
                println("exists " + a);
                continue;
            }
            disassemble(a);
            Function f = createFunction(a, null);
            if (f == null) {
                println("FAILED " + a);
            } else {
                made++;
                println("created " + f.getName() + " " + f.getBody().getNumAddresses() + " bytes");
            }
        }
        println("done, created " + made);
    }
}
