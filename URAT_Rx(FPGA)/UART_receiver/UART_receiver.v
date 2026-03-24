module UART_receiver (
    input        i_clk,
    input        i_rst,
    input        i_rx,
    output [7:0] o_led
);

reg [9:0] rx_cnt; //1 bit extra
always @(posedge i_clk or posedge i_rst) begin
  				  if (i_rst)     rx_cnt <= 10'd0;
				  else if		  (rx_cnt == 10'd325)   rx_cnt <= 10'd0;
				  else         rx_cnt <= rx_cnt + 1'b1;
end

 assign rx_en = (rx_cnt == 10'd0);//it create pulse not a cont clk

reg rx_sync1, rx_sync2;
always @(posedge i_clk) begin
    rx_sync1 <= i_rx;
    rx_sync2 <= rx_sync1;
end

localparam IDLE = 2'b00;
localparam DATA = 2'b01;
localparam STOP = 2'b10;

reg [1:0] state;
reg [3:0] sample;
reg [2:0] bit_idx;
reg [7:0] shift_reg;
reg [7:0] final_data;

always @(posedge i_clk or posedge i_rst) begin
    if (i_rst) begin
        state      <= IDLE;
        sample     <= 4'd0;
        bit_idx    <= 3'd0;
        shift_reg  <= 8'h00;
        final_data <= 8'h00;
    end else begin
        if (rx_en) begin
            case (state)
                IDLE: begin
                    if (!rx_sync2) begin // start bit detect 0
                        if (sample == 4'd7) begin
                            state   <= DATA;
                            sample  <= 4'd0;
                            bit_idx <= 3'd0;
                        end else
                            sample <= sample + 1'b1;
                    end else
                        sample <= 4'd0;
                end

                DATA: begin
                    if (sample == 4'd15) begin
                        shift_reg[bit_idx] <= rx_sync2;
                        sample             <= 4'd0;
                        if (bit_idx == 3'd7)
                            state   <= STOP;
                        else
                            bit_idx <= bit_idx + 1'b1;
                    end else
                        sample <= sample + 1'b1;
                end

                STOP: begin
                    if (sample == 4'd15) begin
                        if (rx_sync2) //stop bit detect toj data aapvano 
                            final_data <= shift_reg;
                        state   <= IDLE;
                        sample  <= 4'd0;
                        bit_idx <= 3'd0;
                    end else
                        sample <= sample + 1'b1;
                end

                default: state <= IDLE;
            endcase
        end
    end
end

assign o_led = final_data;

endmodule
