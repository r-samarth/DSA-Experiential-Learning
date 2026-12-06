CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -O2
BUILD_DIR = build

Q7 = $(BUILD_DIR)/q7_forensic
Q8 = $(BUILD_DIR)/q8_traffic
Q9 = $(BUILD_DIR)/q9_undo_redo
Q10 = $(BUILD_DIR)/q10_hospital

.PHONY: all clean demos q7 q8 q9 q10

all: $(Q7) $(Q8) $(Q9) $(Q10)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(Q7): src/q7_digital_forensic_evidence_management.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $< -o $@

$(Q8): src/q8_smart_city_traffic_management.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $< -o $@

$(Q9): src/q9_undo_redo_document_editor.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $< -o $@

$(Q10): src/q10_hospital_resource_allocation.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $< -o $@

q7: $(Q7)
	./$(Q7)

q8: $(Q8)
	./$(Q8)

q9: $(Q9)
	./$(Q9)

q10: $(Q10)
	./$(Q10)

demos: all
	printf '10\n0\n' | ./$(Q7)
	printf '6\n0\n' | ./$(Q8)
	printf '8\n0\n' | ./$(Q9)
	printf '6\n0\n' | ./$(Q10)

clean:
	rm -rf $(BUILD_DIR)
