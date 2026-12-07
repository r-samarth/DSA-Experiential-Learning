CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -O2
BUILD_DIR = build

Q1 = $(BUILD_DIR)/q1
Q2 = $(BUILD_DIR)/q2
Q3 = $(BUILD_DIR)/q3
Q4 = $(BUILD_DIR)/q4
Q5 = $(BUILD_DIR)/q5
Q6 = $(BUILD_DIR)/q6
Q7 = $(BUILD_DIR)/q7
Q8 = $(BUILD_DIR)/q8
Q9 = $(BUILD_DIR)/q9
Q10 = $(BUILD_DIR)/q10

.PHONY: all clean demos q1 q2 q3 q4 q5 q6 q7 q8 q9 q10

all: $(Q1) $(Q2) $(Q3) $(Q4) $(Q5) $(Q6) $(Q7) $(Q8) $(Q9) $(Q10)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(Q1): src/q1_browser_history_management.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $< -o $@

$(Q2): src/q2_emergency_patient_scheduling.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $< -o $@

$(Q3): src/q3_memory_management_first_fit_best_fit.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $< -o $@

$(Q4): src/q4_database_indexing_btree.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $< -o $@

$(Q5): src/q5_music_playlist_management.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $< -o $@

$(Q6): src/q6_frequently_accessed_records_splay_tree.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $< -o $@

$(Q7): src/q7_digital_forensic_evidence_management.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $< -o $@

$(Q8): src/q8_smart_city_traffic_management.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $< -o $@

$(Q9): src/q9_undo_redo_document_editor.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $< -o $@

$(Q10): src/q10_hospital_resource_allocation.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $< -o $@

q1: $(Q1)
	./$(Q1)

q2: $(Q2)
	./$(Q2)

q3: $(Q3)
	./$(Q3)

q4: $(Q4)
	./$(Q4)

q5: $(Q5)
	./$(Q5)

q6: $(Q6)
	./$(Q6)

q7: $(Q7)
	./$(Q7)

q8: $(Q8)
	./$(Q8)

q9: $(Q9)
	./$(Q9)

q10: $(Q10)
	./$(Q10)

demos: all
	./$(Q1)
	./$(Q2)
	./$(Q3)
	./$(Q4)
	./$(Q5)
	./$(Q6)
	printf '10\n0\n' | ./$(Q7)
	printf '6\n0\n' | ./$(Q8)
	printf '8\n0\n' | ./$(Q9)
	printf '6\n0\n' | ./$(Q10)

clean:
	rm -rf $(BUILD_DIR)
