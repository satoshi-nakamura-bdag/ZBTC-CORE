package org.zbtc.wallet

import android.os.Bundle
import androidx.activity.ComponentActivity
import androidx.activity.compose.setContent
import androidx.compose.foundation.background
import androidx.compose.foundation.layout.Arrangement
import androidx.compose.foundation.layout.Column
import androidx.compose.foundation.layout.Row
import androidx.compose.foundation.layout.Spacer
import androidx.compose.foundation.layout.fillMaxSize
import androidx.compose.foundation.layout.fillMaxWidth
import androidx.compose.foundation.layout.height
import androidx.compose.foundation.layout.padding
import androidx.compose.foundation.rememberScrollState
import androidx.compose.foundation.shape.CircleShape
import androidx.compose.foundation.shape.RoundedCornerShape
import androidx.compose.foundation.verticalScroll
import androidx.compose.material3.Button
import androidx.compose.material3.ButtonDefaults
import androidx.compose.material3.Card
import androidx.compose.material3.CardDefaults
import androidx.compose.material3.MaterialTheme
import androidx.compose.material3.OutlinedButton
import androidx.compose.material3.Surface
import androidx.compose.material3.Text
import androidx.compose.runtime.Composable
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.graphics.Brush
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.text.font.FontWeight
import androidx.compose.ui.unit.dp
import androidx.compose.ui.unit.sp

private val Ink = Color(0xFF08090B)
private val Panel = Color(0xFF15171B)
private val Silver = Color(0xFFE2E5E9)
private val Muted = Color(0xFF9299A3)
private val Accent = Color(0xFFC6CBD2)

class MainActivity : ComponentActivity() {
    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        setContent { ZbtcWalletApp() }
    }
}

@Composable
private fun ZbtcWalletApp() {
    MaterialTheme {
        Surface(
            modifier = Modifier.fillMaxSize(),
            color = Ink
        ) {
            Column(
                modifier = Modifier
                    .fillMaxSize()
                    .verticalScroll(rememberScrollState())
                    .padding(horizontal = 20.dp, vertical = 18.dp),
                verticalArrangement = Arrangement.spacedBy(22.dp)
            ) {
                Header()
                BalanceCard()
                QuickActions()
                ActivitySection()
                SecurityFooter()
            }
        }
    }
}

@Composable
private fun Header() {
    Row(
        modifier = Modifier.fillMaxWidth(),
        verticalAlignment = Alignment.CenterVertically,
        horizontalArrangement = Arrangement.SpaceBetween
    ) {
        Column(verticalArrangement = Arrangement.spacedBy(3.dp)) {
            Text("ZBTC", color = Silver, fontSize = 23.sp, fontWeight = FontWeight.Bold, letterSpacing = 3.sp)
            Text("YOUR MONEY. YOUR KEYS.", color = Muted, fontSize = 9.sp, letterSpacing = 1.8.sp)
        }
        Surface(shape = CircleShape, color = Panel) {
            Text("Z", modifier = Modifier.padding(horizontal = 15.dp, vertical = 9.dp), color = Silver, fontWeight = FontWeight.Bold)
        }
    }
}

@Composable
private fun BalanceCard() {
    Card(
        modifier = Modifier.fillMaxWidth(),
        shape = RoundedCornerShape(26.dp),
        colors = CardDefaults.cardColors(containerColor = Panel)
    ) {
        Column(
            modifier = Modifier
                .background(Brush.linearGradient(listOf(Color(0xFF292D33), Panel, Color(0xFF101114))))
                .padding(22.dp),
            verticalArrangement = Arrangement.spacedBy(14.dp)
        ) {
            Text("TOTAL BALANCE", color = Muted, fontSize = 10.sp, letterSpacing = 2.sp)
            Text("— ZBTC", color = Silver, fontSize = 34.sp, fontWeight = FontWeight.SemiBold)
            Text("Connect or create a wallet to view your balance.", color = Muted, fontSize = 12.sp)
            Spacer(modifier = Modifier.height(4.dp))
            Row(horizontalArrangement = Arrangement.spacedBy(8.dp)) {
                Surface(color = Color(0xFF343941), shape = RoundedCornerShape(50)) {
                    Text("MAINNET NOT LIVE", color = Accent, fontSize = 9.sp, modifier = Modifier.padding(horizontal = 11.dp, vertical = 7.dp), letterSpacing = 1.sp)
                }
            }
        }
    }
}

@Composable
private fun QuickActions() {
    Row(modifier = Modifier.fillMaxWidth(), horizontalArrangement = Arrangement.spacedBy(10.dp)) {
        ActionButton("Receive", Modifier.weight(1f), true)
        ActionButton("Send", Modifier.weight(1f), false)
        ActionButton("Buy", Modifier.weight(1f), false)
    }
}

@Composable
private fun ActionButton(label: String, modifier: Modifier, primary: Boolean) {
    if (primary) {
        Button(
            onClick = {},
            modifier = modifier.height(52.dp),
            shape = RoundedCornerShape(16.dp),
            colors = ButtonDefaults.buttonColors(containerColor = Silver, contentColor = Ink)
        ) {
            Text(label, fontWeight = FontWeight.SemiBold)
        }
    } else {
        OutlinedButton(
            onClick = {},
            modifier = modifier.height(52.dp),
            shape = RoundedCornerShape(16.dp),
            colors = ButtonDefaults.outlinedButtonColors(contentColor = Silver)
        ) {
            Text(label, fontWeight = FontWeight.Medium)
        }
    }
}

@Composable
private fun ActivitySection() {
    Column(verticalArrangement = Arrangement.spacedBy(12.dp)) {
        Row(modifier = Modifier.fillMaxWidth(), horizontalArrangement = Arrangement.SpaceBetween) {
            Text("Recent activity", color = Silver, fontSize = 17.sp, fontWeight = FontWeight.SemiBold)
            Text("VIEW ALL", color = Muted, fontSize = 9.sp, letterSpacing = 1.2.sp)
        }
        Card(
            modifier = Modifier.fillMaxWidth(),
            shape = RoundedCornerShape(20.dp),
            colors = CardDefaults.cardColors(containerColor = Panel)
        ) {
            Column(
                modifier = Modifier.fillMaxWidth().padding(18.dp),
                horizontalAlignment = Alignment.CenterHorizontally,
                verticalArrangement = Arrangement.spacedBy(7.dp)
            ) {
                Text("No transactions yet", color = Silver, fontWeight = FontWeight.Medium)
                Text("Your ZBTC activity will appear here.", color = Muted, fontSize = 12.sp)
            }
        }
    }
}

@Composable
private fun SecurityFooter() {
    Column(
        modifier = Modifier.fillMaxWidth().padding(top = 2.dp, bottom = 20.dp),
        horizontalAlignment = Alignment.CenterHorizontally,
        verticalArrangement = Arrangement.spacedBy(5.dp)
    ) {
        Text("SELF-CUSTODY WALLET", color = Accent, fontSize = 9.sp, letterSpacing = 1.6.sp)
        Text("Keys stay under your control. Never share your recovery phrase.", color = Muted, fontSize = 10.sp)
    }
}
