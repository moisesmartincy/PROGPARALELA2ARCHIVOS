/*
 * Creado por SharpDevelop.
 * Usuario: ANDRES MAYDANA
 * Fecha: 15/9/2025
 * Hora: 16:50
 * 
 * Para cambiar esta plantilla use Herramientas | Opciones | Codificación | Editar Encabezados Estándar
 */
using System;
using System.Threading;
namespace dat241funciones
{
	class Program
	{
		public static void Main(string[] args)
		{
			// declaramos 2 hilos
			Thread hilo1 = new Thread(funcionParalela);
			Thread hilo2 = new Thread(funcionParalela);
			Thread hilo3 = new Thread(funcionParalela);
			
			// inicializamos cada hilo
			hilo1.Start(1);
			hilo2.Start(2);
			hilo3.Start(3);
			
			hilo1.Join();
			hilo2.Join();
			hilo3.Join();
			
			Console.Write("Press any key to continue . . . ");
			Console.ReadKey(true);
		}
		public static void funcionParalela(object i){
			Console.WriteLine("Se ejecuta el hilo " + i.ToString());
		}
	}
}