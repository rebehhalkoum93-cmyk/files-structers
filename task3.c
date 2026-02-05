


int compare_Enrrbh(type_enrg donne, type_enrg key)
{
    if ((donne.to == key.to) && (donne.from == key.from) && 
        (donne.rating == key.rating) && (donne.timestamp == key.timestamp))
        return 0;
        if (donne.from > key.from)
        return 1;  
    else if (donne.from < key.from)
        return -1; 
    
    
    if (donne.to > key.to)
        return 1;
    else if (donne.to < key.to)
        return -1;
    
    
    if (donne.timestamp > key.timestamp)
        return 1;
    else if (donne.timestamp < key.timestamp)
        return -1;
    
   
    if (donne.rating > key.rating)
        return 1;
    else if (donne.rating < key.rating)
        return -1;
    
    return 0; 
}

void quicksort(type_enrg *tab, int left, int right)
{
    if (left >= right) return;
    
    type_enrg pivot = tab[(left + right) / 2];
    int i = left - 1;
    int j = right + 1;
    
    while (1) {
        do { i++; } while (compare_Enrrbh(tab[i], pivot) < 0);
        do { j--; } while (compare_Enrrbh(tab[j], pivot) > 0);
        
        if (i >= j) break;
        
        // Swap
        type_enrg temp = tab[i];
        tab[i] = tab[j];
        tab[j] = temp;
    }
    
    quicksort(tab, left, j);
    quicksort(tab, j + 1, right);
}

void sort_records(type_enrg *tab, int count)
{
    if (count <= 1){ return;}else{
    quicksort(tab, 0, count - 1);}
}

void reorg(char *tof_filename, char *lnof_filename)
{
    block_TOF *f = NULL;
    block_TOF *mer = NULL;
    block_LNOF *l = NULL;
    
    // Use dynamic tab
    type_enrg *tab = malloc(MAX_TEMP_RECORDS * sizeof(type_enrg));
   
    
    tab_block_tof buf_tof, buf2_tof;
    tab_block_lnof buf_lnof;
    
    // Open files
    TOF_open(&f, tof_filename, 'E');
    LNOF_open(&l, lnof_filename, 'E');
    TOF_open(&mer, "merged.txt", 'N');
    
    int total_count = 0;
    int num_b = 0, num_ins = 0;
    
   
    
    // Collect all records from TOF blocks and their overflow chains
    for (int a = 1; a <= f->h.nBlock; a++)
    {
        TOF_readBlock(f, a, &buf_tof);
        
        // Add main block records
        for (int j = 0; j < buf_tof.nb; j++)
        {
            if (total_count >= MAX_TEMP_RECORDS) {
                printf("fetna size l max");
                free(tab);
                TOF_close(mer);
                TOF_close(f);
                LNOF_close(l);
            }
            tab[total_count] = buf_tof.tab[j];
            total_count++;
        }
        
        // Process overflow chain if it exists
        if (buf_tof.overflow_head != -1) {
            long curr = buf_tof.overflow_head;
            while (curr != -1) {
                LNOF_readBlock(l, curr, &buf_lnof);
                
                for (int j = 0; j < buf_lnof.nb; j++) {
                    if (total_count >= MAX_TEMP_RECORDS) {
                printf("fetna size l max");
                free(tab);
                TOF_close(mer);
                TOF_close(f);
                LNOF_close(l);
            }
                    tab[total_count] = buf_lnof.tab[j];
                    total_count++;
                }
                curr = buf_lnof.next;
            }
        }
    }
    
    printf("Collected %d total records for sorting\n", total_count);
    
    // Sort all records
    sort_records(tab, total_count);
    
    // Write sorted records to new TOF file 
    buf2_tof.nb = 0;
    buf2_tof.overflow_head = -1;
    buf2_tof.overflow_tail = -1;
    
    for (int i = 0; i < total_count; i++)
    {
        buf2_tof.tab[buf2_tof.nb] = tab[i];
        buf2_tof.nb++;
        num_ins++;
        
        if (buf2_tof.nb >= BLOCK_CAPACITY)
        {
            num_b++;
            TOF_writeBlock(mer, num_b, &buf2_tof);
            buf2_tof.nb = 0;
            buf2_tof.overflow_head = -1;
            buf2_tof.overflow_tail = -1;
        }
    }
    
    // l block lkhr
    if (buf2_tof.nb > 0)
    {
        num_b++;
        TOF_writeBlock(mer, num_b, &buf2_tof);
    }
    
    // Update headers for the new file
    setHeader_tof(mer, "nBlock", num_b);
    setHeader_tof(mer, "nIns", num_ins);
    setHeader_tof(mer, "nOver", 0);  
    
   
    
    
    free(tab);
    TOF_close(mer);
    TOF_close(f);
    LNOF_close(l);
}

