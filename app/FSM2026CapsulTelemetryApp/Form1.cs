using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Diagnostics;
using System.Drawing;
using System.IO.Ports;
using System.Linq;
using System.Net.Configuration;
using System.Text;
using System.Threading;
using System.Threading.Tasks;
using System.Windows.Forms;

namespace FSM2026CapsulTelemetryApp
{
    public partial class Form1 : Form
    {

        public String val = "";

        public bool isListen = false;

        CancellationTokenSource cts = new CancellationTokenSource();

        public Form1()
        {
            InitializeComponent();
        }

        private void Form1_Load(object sender, EventArgs e)
        {

            string[] portlar = SerialPort.GetPortNames();
            
            comboBox1.Items.AddRange(portlar);
            
            
        }



        private void connect_Click(object sender, EventArgs e)
        {
            connect.Enabled = false;
            closeConnect.Enabled = true;

            serialPort1 = new SerialPort();
            serialPort1.PortName = comboBox1.SelectedItem.ToString();
            serialPort1.BaudRate = 115200;
            serialPort1.DataReceived += serialPort1_DataReceived;
            serialPort1.Open();

            serialPort1.WriteLine(" ");


            label11.Text = "Bağlandı";
            
        }


        private async void button6_Click(object sender, EventArgs e)
        {
            button6.Enabled = false;
            button7.Enabled = true; 
            isListen = true;


            while (isListen)
            {

                serialPort1.WriteLine("check");
                await Task.Delay(800);

            }
        }

        private void button7_Click(object sender, EventArgs e)
        {
            button7.Enabled = false;
            button6.Enabled = true;    
            cts.Cancel();
            serialPort1.DiscardOutBuffer();
            serialPort1.DiscardInBuffer();
            serialPort1.Close();
            System.Threading.Thread.Sleep(1);
            serialPort1.Open();
            isListen = false;
        }

        private async void button2_Click(object sender, EventArgs e)
        {
            await Task.Run(() => serialPort1.WriteLine("pompaAc"));
        }

        private async void button1_Click(object sender, EventArgs e)
        {
            String msg = textBox1.Text + "L";
            await Task.Run(() => serialPort1.WriteLine(msg));
        }

        private async void button3_Click(object sender, EventArgs e)
        {
            await Task.Run(() => serialPort1.WriteLine("pompaKapa"));
        }

        private async void button4_Click(object sender, EventArgs e)
        {
            await Task.Run(() => serialPort1.WriteLine("buzzerAc"));
        }

        private async void button5_Click(object sender, EventArgs e)
        {
            await Task.Run(() => serialPort1.WriteLine("buzzerKapa"));
        }

        private void closeConnect_Click(object sender, EventArgs e)
        {

            connect.Enabled = true;
            closeConnect.Enabled = false;
            serialPort1.Close();
            

        }

        private void serialPort1_DataReceived(object sender, SerialDataReceivedEventArgs e)
        {
            SerialPort sp = (SerialPort)sender;
            string val = sp.ReadLine();
            if (val == null || val == "" || val == " ")
            {
                return;
            }

            val = val.Trim();

            this.Invoke(new Action(() =>
            {
              

                Console.WriteLine(val);


                if (val.StartsWith("%"))
                {

                    val.Trim();
                    label9.Text = val;
                }

                if (val.StartsWith("M"))
                {
                    val = val.Substring(1);
                    val.Trim();
                    label4.Text = val + " cm";
                }

                if (val.StartsWith("C"))
                {
                    val = val.Substring(1);
                    val.Trim();
                    label5.Text = val + " *C";
                }



                if (val.StartsWith("I"))
                {
                    val = val.Substring(1);
                    val.Trim();

                    if (val == "gazVar")
                    {
                        label8.Text = "Ortamda Zararlı Gaz Var! ";
                    }
                    if (val == "gazYok")
                    {
                        label8.Text = "Ortamda Zararlı Gaz Yok ";
                    }

                    if (val == "pompaAcik")
                    {

                        label7.Text = "Su Pompası Açık";

                    }

                    if (val == "pompaKapali")
                    {

                        label7.Text = "Su Pompası Kapalı";

                    }
                }



            }));
        }
    }
}
